/*
 *  emoji-picker - pick an emoji, get it on the clipboard (or printed with --print)
 *
 *  The window is emojipicker.c, the chooser l3afpad uses too. With an emoji picked the
 *  window goes away, but the program stays in the background while the clipboard is
 *  its own (X11 keeps a clipboard only as long as its owner runs), like xclip does,
 *  and ends when something else is copied. A clipboard manager gets it as well.
 *
 *  With 📌 down the window stays: each emoji picked is added to a line at the bottom,
 *  and the clipboard holds that whole line (which can be edited).
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 */

#include "emojipicker.h"

#define VERSION "1.1"

static gboolean opt_print, opt_version;
static GtkWidget *window, *keep, *collected;
static gboolean owner; /* the clipboard is ours */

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
	if (!gtk_widget_get_visible(window))
		gtk_main_quit();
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

/* ---- the window --------------------------------------------------------------------------- */

static gboolean quit_later(gpointer data)
{
	gtk_main_quit();
	return G_SOURCE_REMOVE;
}

/* Closed: the program stays while the clipboard is its own. */
static void close_window(void)
{
	gtk_widget_hide(window);
	if (!owner)
		g_idle_add(quit_later, NULL); /* after the chooser's own idle work: the recent ones */
}

static void picked(const gchar *emoji, gpointer data)
{
	gboolean stay = gtk_toggle_button_get_active(GTK_TOGGLE_BUTTON(keep));

	if (opt_print) {
		g_print("%s\n", emoji);
		if (!stay)
			close_window();
	} else if (stay) { /* added to the line, which copies itself */
		gint end = gtk_entry_get_text_length(GTK_ENTRY(collected));

		gtk_editable_insert_text(GTK_EDITABLE(collected), emoji, -1, &end);
	} else {
		copy(emoji);
		close_window();
	}
}

static void on_collected_changed(GtkEditable *entry)
{
	const gchar *s = gtk_entry_get_text(GTK_ENTRY(entry));

	if (*s)
		copy(s);
}

static void on_collected_clear(GtkEntry *entry)
{
	gtk_entry_set_text(entry, "");
}

static void on_keep_toggled(GtkToggleButton *button)
{
	gboolean on = gtk_toggle_button_get_active(button);

	gtk_widget_set_visible(collected, on && !opt_print);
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

int main(int argc, char **argv)
{
	GOptionEntry entries[] = {
		{ "print", 'p', 0, G_OPTION_ARG_NONE, &opt_print, "Print the emoji instead of copying it to the clipboard", NULL },
		{ "version", 0, 0, G_OPTION_ARG_NONE, &opt_version, "Show the version", NULL },
		{ NULL, 0, 0, G_OPTION_ARG_NONE, NULL, NULL, NULL }
	};
	GError *error = NULL;
	GtkWidget *row;

	if (!gtk_init_with_args(&argc, &argv, "- pick an emoji: copied to the clipboard. The hand: skin tone, right click: one emoji's; "
		"Ctrl+wheel, Ctrl+plus/minus/0: size; the pin: keep the window to pick several; Esc: close", entries, NULL, &error)) {
		g_printerr("emoji-picker: %s\n", error ? error->message : "cannot open the display");
		return 1;
	}
	if (opt_version) {
		g_print("emoji-picker %s\n", VERSION);
		return 0;
	}
	window = emoji_picker_window_new(picked, NULL);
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
	keep = gtk_toggle_button_new_with_label("\xf0\x9f\x93\x8c"); /* 📌 */
	gtk_button_set_relief(GTK_BUTTON(keep), GTK_RELIEF_NONE);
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
	on_keep_toggled(GTK_TOGGLE_BUTTON(keep));
	g_signal_connect(keep, "toggled", G_CALLBACK(on_keep_toggled), NULL);

	gtk_widget_show(window);
	gtk_main();
	g_settings_sync(); /* the recent ones */
	return 0;
}
