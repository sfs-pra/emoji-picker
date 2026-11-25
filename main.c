/*
 *  emoji-picker - pick an emoji: on the clipboard, typed into the window you were in
 *  (--type), or printed (--print)
 *
 *  The window is emojipicker.c, the chooser l3afpad uses too. With an emoji picked the
 *  window goes away, but the program stays in the background while the clipboard is
 *  its own (X11 keeps a clipboard only as long as its owner runs), like xclip does,
 *  and ends when something else is copied. A clipboard manager gets it as well.
 *
 *  With the pin (📌) down the window stays: each emoji picked is added to a line at the bottom,
 *  and the clipboard holds that whole line (which can be edited); with --type the line
 *  is typed when the window is closed.
 *
 *  One program runs at a time: starting it again shows its window, or hides it when it
 *  is in front, so one hotkey opens and closes it.
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 */

#include "emojipicker.h"

#define VERSION "1.4.1"
#define TYPE_DELAY 250 /* ms for the window manager to give the focus back */

static GtkApplication *app;
static GtkWidget *window, *keep, *collected;
static gboolean owner;			/* the clipboard is ours */
static gboolean mode_print, mode_type;	/* of the start that showed the window */
static GApplicationCommandLine *caller;	/* --print: the start waiting for the emoji */
static gboolean printed;
static gint busy;			/* typing in progress */
static gint exit_code;			/* 1: --print in this process ended without an emoji */

/* The few texts in the desktop's language, else English (GTK has none of them). */
enum { T_KEEP, T_COLLECTED };
static const gchar *text(gint which)
{
	static const gchar *texts[][3] = {
		{ "ru", "Не закрывать окно: выбрать несколько эмодзи", "Выбранные эмодзи, копируются вместе" },
		{ "uk", "Не закривати вікно: вибрати кілька емодзі", "Вибрані емодзі, копіюються разом" },
		{ "be", "Не закрываць акно: выбраць некалькі эмодзі", "Выбраныя эмодзі, капіююцца разам" },
		{ "", "Keep the window open: pick several emoji", "The emoji picked, copied together" },
	};
	const gchar *lang = pango_language_to_string(gtk_get_default_language());
	guint i;

	for (i = 0; !g_str_has_prefix(lang, texts[i][0]); i++);
	return texts[i][which + 1];
}

/* ---- settings: [emoji-picker] in ~/.config/emojipicker.conf, beside the chooser's ---------- */

static gchar *conf_file(void)
{
	return g_build_filename(g_get_user_config_dir(), "emojipicker.conf", NULL);
}

static gboolean keep_load(void)
{
	GKeyFile *kf = g_key_file_new();
	gchar *path = conf_file();
	gboolean on = g_key_file_load_from_file(kf, path, G_KEY_FILE_NONE, NULL)
		&& g_key_file_get_boolean(kf, "emoji-picker", "keep-open", NULL);

	g_key_file_free(kf);
	g_free(path);
	return on;
}

static void keep_save(gboolean on)
{
	GKeyFile *kf = g_key_file_new();
	gchar *path = conf_file();

	g_mkdir_with_parents(g_get_user_config_dir(), 0700);
	g_key_file_load_from_file(kf, path, G_KEY_FILE_KEEP_COMMENTS, NULL);
	g_key_file_set_boolean(kf, "emoji-picker", "keep-open", on);
	g_key_file_save_to_file(kf, path, NULL);
	g_key_file_free(kf);
	g_free(path);
}

/* ---- ending ------------------------------------------------------------------------------- */

static gboolean quit_later(gpointer data)
{
	if (!gtk_widget_get_visible(window) && !owner && !busy)
		g_application_quit(G_APPLICATION(app));
	return G_SOURCE_REMOVE;
}

/* With the window hidden, the program ends when it holds nothing: no clipboard, no typing.
 * In an idle call: after the chooser's own idle work, the recent ones. */
static void maybe_quit(void)
{
	g_idle_add(quit_later, NULL);
}

/* ---- the clipboard ------------------------------------------------------------------------ */

static void on_clipboard_get(GtkClipboard *clipboard, GtkSelectionData *selection, guint info, gpointer data)
{
	gtk_selection_data_set_text(selection, data, -1);
}

/* something else was copied (or our own next text) */
static void on_clipboard_clear(GtkClipboard *clipboard, gpointer data)
{
	g_free(data);
	owner = FALSE;
	maybe_quit();
}

static void copy(const gchar *s)
{
	GtkClipboard *clipboard = gtk_clipboard_get(GDK_SELECTION_CLIPBOARD);
	GtkTargetList *list = gtk_target_list_new(NULL, 0);
	GtkTargetEntry *targets;
	gint n;

	gtk_target_list_add_text_targets(list, 0);
	targets = gtk_target_table_new_from_list(list, &n);
	owner = gtk_clipboard_set_with_data(clipboard, targets, n, on_clipboard_get, on_clipboard_clear, g_strdup(s));
	if (owner) {
		gtk_clipboard_set_can_store(clipboard, NULL, 0);
		gtk_clipboard_store(clipboard);
	}
	gtk_target_table_free(targets, n);
	gtk_target_list_unref(list);
}

/* ---- typing into the window that had the focus ------------------------------------------- */

static gboolean type_now(gpointer data)
{
	gchar *s = data;
	gboolean wayland = g_getenv("WAYLAND_DISPLAY") != NULL;
	gchar *tool = g_find_program_in_path(wayland ? "wtype" : "xdotool");
	GError *error = NULL;

	if (tool) {
		gchar *xdo[] = { tool, "type", "--clearmodifiers", "--", s, NULL };
		gchar *wt[] = { tool, "--", s, NULL };

		if (!g_spawn_sync(NULL, wayland ? wt : xdo, NULL, 0, NULL, NULL, NULL, NULL, NULL, &error)) {
			g_printerr("emoji-picker: %s\n", error->message);
			g_error_free(error);
			copy(s);
		}
	} else {
		g_printerr("emoji-picker: --type needs %s; the emoji is on the clipboard\n", wayland ? "wtype" : "xdotool");
		copy(s);
	}
	g_free(tool);
	g_free(s);
	busy--;
	maybe_quit();
	return G_SOURCE_REMOVE;
}

static void type_later(const gchar *s)
{
	busy++;
	g_timeout_add(TYPE_DELAY, type_now, g_strdup(s));
}

/* ---- the window --------------------------------------------------------------------------- */

static void release_caller(void)
{
	if (!caller)
		return;
	if (!printed)
		g_application_command_line_set_exit_status(caller, 1);
	g_clear_object(&caller);	/* that start ends now */
}

static void close_window(void)
{
	const gchar *line = gtk_entry_get_text(GTK_ENTRY(collected));

	gtk_widget_hide(window);
	if (mode_print && !printed && !caller)
		exit_code = 1;
	if (mode_type && gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(keep)) && *line)
		type_later(line);
	gtk_entry_set_text(GTK_ENTRY(collected), "");
	release_caller();
	maybe_quit();
}

static void picked(const gchar *emoji, gpointer data)
{
	gboolean stay = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(keep));

	if (mode_print) {
		if (caller)
			g_application_command_line_print(caller, "%s\n", emoji);
		else
			g_print("%s\n", emoji);
		printed = TRUE;
		if (!stay)
			close_window();
	} else if (stay) { /* added to the line, which copies itself */
		gint end = gtk_entry_get_text_length(GTK_ENTRY(collected));

		gtk_editable_insert_text(GTK_EDITABLE(collected), emoji, -1, &end);
	} else if (mode_type) {
		type_later(emoji);
		close_window();
	} else {
		copy(emoji);
		close_window();
	}
}

static void on_collected_changed(GtkEditable *entry)
{
	const gchar *s = gtk_entry_get_text(GTK_ENTRY(entry));

	if (*s && !mode_type)
		copy(s);
}

static void on_collected_clear(GtkEntry *entry)
{
	gtk_entry_set_text(entry, "");
}

static void on_keep_toggled(GtkToggleButton *button)
{
	gboolean on = gtk_toggle_button_get_active(button);

	gtk_widget_set_visible(collected, on && !mode_print);
	keep_save(on);
}

static gboolean on_key_press(GtkWidget *widget, GdkEventKey *event)
{
	if (event->keyval != GDK_KEY_Escape)
		return FALSE;
	close_window();
	return TRUE;
}

static gboolean on_delete(GtkWidget *widget)
{
	close_window();
	return TRUE;
}

static void create_window(void)
{
	GtkWidget *row;
	GtkCssProvider *css;

	window = emoji_picker_window_new(picked, NULL);
	gtk_window_set_application(GTK_WINDOW(window), app);
	gtk_window_set_title(GTK_WINDOW(window), "Emoji");
	gtk_window_set_icon_name(GTK_WINDOW(window), "face-smile");
	gtk_window_set_position(GTK_WINDOW(window), GTK_WIN_POS_MOUSE);
	gtk_window_set_type_hint(GTK_WINDOW(window), GDK_WINDOW_TYPE_HINT_DIALOG);
	gtk_window_set_keep_above(GTK_WINDOW(window), TRUE);
	g_signal_connect(window, "key-press-event", G_CALLBACK(on_key_press), NULL);
	g_signal_connect(window, "delete-event", G_CALLBACK(on_delete), NULL);

	/* a row above the section buttons: 📌 and the line of emoji picked */
	row = gtk_box_new(GTK_ORIENTATION_HORIZONTAL, 4);
	g_object_set(row, "margin", 4, NULL);
	keep = gtk_toggle_button_new();
	gtk_container_add(GTK_CONTAINER(keep), gtk_icon_theme_has_icon(gtk_icon_theme_get_default(), "view-pin-symbolic")
		? gtk_image_new_from_icon_name("view-pin-symbolic", GTK_ICON_SIZE_BUTTON)
		: gtk_icon_theme_has_icon(gtk_icon_theme_get_default(), "changes-prevent-symbolic") /* older Adwaita: a lock */
		? gtk_image_new_from_icon_name("changes-prevent-symbolic", GTK_ICON_SIZE_BUTTON)
		: gtk_label_new("\xf0\x9f\x93\x8c")); /* 📌 */
	gtk_button_set_relief(GTK_BUTTON(keep), GTK_RELIEF_NONE);
	gtk_style_context_add_class(gtk_widget_get_style_context(keep), "pin");
	css = gtk_css_provider_new(); /* monochrome, in the accent color while down */
	gtk_css_provider_load_from_data(css, "button.pin:checked image, button.pin:checked label "
		"{ color: @theme_selected_bg_color; }", -1, NULL);
	gtk_style_context_add_provider_for_screen(gtk_widget_get_screen(keep), GTK_STYLE_PROVIDER(css),
		GTK_STYLE_PROVIDER_PRIORITY_APPLICATION);
	g_object_unref(css);
	gtk_widget_set_focus_on_click(keep, FALSE);
	gtk_widget_set_tooltip_text(keep, text(T_KEEP));
	gtk_box_pack_start(GTK_BOX(row), keep, FALSE, FALSE, 0);
	collected = gtk_entry_new();
	gtk_entry_set_placeholder_text(GTK_ENTRY(collected), text(T_COLLECTED));
	gtk_entry_set_icon_from_icon_name(GTK_ENTRY(collected), GTK_ENTRY_ICON_SECONDARY, "edit-clear-symbolic");
	g_signal_connect(collected, "changed", G_CALLBACK(on_collected_changed), NULL);
	g_signal_connect(collected, "icon-press", G_CALLBACK(on_collected_clear), NULL);
	gtk_widget_set_no_show_all(collected, TRUE);
	gtk_box_pack_start(GTK_BOX(row), collected, TRUE, TRUE, 0);
	gtk_box_pack_end(GTK_BOX(gtk_bin_get_child(GTK_BIN(window))), row, FALSE, FALSE, 0);
	gtk_widget_show_all(row);
	gtk_toggle_button_set_active(GTK_TOGGLE_BUTTON(keep), keep_load());
	g_signal_connect(keep, "toggled", G_CALLBACK(on_keep_toggled), NULL);
}

/* Every start, the first one and the ones after it (which hand it over and wait). */
static gint on_command_line(GApplication *application, GApplicationCommandLine *cl)
{
	GVariantDict *options = g_application_command_line_get_options_dict(cl);
	gboolean print = g_variant_dict_contains(options, "print");

	/* the hotkey again: away (not for --print, a script waiting for an emoji) */
	if (!print && window && gtk_widget_get_visible(window) && gtk_window_is_active(GTK_WINDOW(window))) {
		close_window();
		return 0;
	}
	if (!window)
		create_window();
	release_caller();
	mode_print = print;
	mode_type = !mode_print && g_variant_dict_contains(options, "type");
	printed = FALSE;
	if (mode_print && g_application_command_line_get_is_remote(cl))
		caller = g_object_ref(cl); /* it waits until the emoji is printed to it */
	on_keep_toggled(GTK_TOGGLE_BUTTON(keep));
	gtk_window_present(GTK_WINDOW(window));
	return 0;
}

static gint on_local_options(GApplication *application, GVariantDict *options)
{
	if (g_variant_dict_contains(options, "version")) {
		g_print("emoji-picker %s\n", VERSION);
		return 0;
	}
	return -1;
}

int main(int argc, char **argv)
{
	GOptionEntry entries[] = {
		{ "type", 't', 0, G_OPTION_ARG_NONE, NULL,
		  "Type the emoji into the window that had the focus (xdotool, on Wayland wtype)", NULL },
		{ "print", 'p', 0, G_OPTION_ARG_NONE, NULL, "Print the emoji instead of copying it to the clipboard", NULL },
		{ "version", 0, 0, G_OPTION_ARG_NONE, NULL, "Show the version", NULL },
		{ NULL, 0, 0, G_OPTION_ARG_NONE, NULL, NULL, NULL }
	};
	gint status;

	app = gtk_application_new("io.github.sfslinux.EmojiPicker", G_APPLICATION_HANDLES_COMMAND_LINE);
	g_application_add_main_option_entries(G_APPLICATION(app), entries);
	g_application_set_option_context_summary(G_APPLICATION(app),
		"Pick an emoji: it is copied to the clipboard. The hand: skin tone, right click: one emoji's;\n"
		"Ctrl+wheel, Ctrl+plus/minus/0: size; the pin: keep the window to pick several; Esc: close.\n"
		"Started again, it shows its window, or hides it when it is in front.");
	g_signal_connect(app, "command-line", G_CALLBACK(on_command_line), NULL);
	g_signal_connect(app, "handle-local-options", G_CALLBACK(on_local_options), NULL);
	status = g_application_run(G_APPLICATION(app), argc, argv);
	g_settings_sync(); /* the recent ones */
	g_object_unref(app);
	return status ? status : exit_code;
}
