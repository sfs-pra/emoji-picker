/*
 *  emoji-picker - pick an emoji, get it on the clipboard (or printed with --print)
 *
 *  The window is emojipicker.c, the chooser l3afpad uses too. With an emoji picked the
 *  window goes away, but the program stays in the background while the clipboard is
 *  its own (X11 keeps a clipboard only as long as its owner runs), like xclip does,
 *  and ends when something else is copied. A clipboard manager gets it as well.
 *
 *  This program is free software; you can redistribute it and/or modify
 *  it under the terms of the GNU General Public License as published by
 *  the Free Software Foundation; either version 2 of the License, or
 *  (at your option) any later version.
 */

#include "emojipicker.h"

#define VERSION "1.0"

static gboolean opt_print, opt_version;
static GtkWidget *window;

static void on_clipboard_get(GtkClipboard *clipboard, GtkSelectionData *selection, guint info, gpointer text)
{
	gtk_selection_data_set_text(selection, text, -1);
}

/* something else was copied */
static void on_clipboard_clear(GtkClipboard *clipboard, gpointer text)
{
	g_free(text);
	gtk_main_quit();
}

static gboolean quit_later(gpointer data)
{
	gtk_main_quit();
	return G_SOURCE_REMOVE;
}

static void picked(const gchar *emoji, gpointer data)
{
	GtkClipboard *clipboard = gtk_clipboard_get(GDK_SELECTION_CLIPBOARD);
	GtkTargetList *list;
	GtkTargetEntry *targets;
	gint n;

	gtk_widget_hide(window);
	if (opt_print) {
		g_print("%s\n", emoji);
		g_idle_add(quit_later, NULL); /* after the picker's own idle work: the recent ones */
		return;
	}
	list = gtk_target_list_new(NULL, 0);
	gtk_target_list_add_text_targets(list, 0);
	targets = gtk_target_table_new_from_list(list, &n);
	if (gtk_clipboard_set_with_data(clipboard, targets, n, on_clipboard_get, on_clipboard_clear, g_strdup(emoji))) {
		gtk_clipboard_set_can_store(clipboard, NULL, 0);
		gtk_clipboard_store(clipboard);
	} else
		gtk_main_quit();
	gtk_target_table_free(targets, n);
	gtk_target_list_unref(list);
}

static gboolean on_key_press(GtkWidget *window, GdkEventKey *event)
{
	if (event->keyval != GDK_KEY_Escape)
		return FALSE;
	gtk_main_quit();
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

	if (!gtk_init_with_args(&argc, &argv, "- pick an emoji: copied to the clipboard. The hand: skin tone, right click: one emoji's; "
		"Ctrl+wheel, Ctrl+plus/minus/0: size; Esc: close", entries, NULL, &error)) {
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
	g_signal_connect(window, "delete-event", G_CALLBACK(gtk_main_quit), NULL);
	gtk_widget_show(window);
	gtk_main();
	g_settings_sync(); /* the recent ones */
	return 0;
}
