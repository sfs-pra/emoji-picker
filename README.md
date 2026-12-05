# emoji-picker

A small GTK 3 window to pick an emoji: it goes to the clipboard, is typed
into the window you were in (`--type`), or printed (`--print`). Works with any emoji font, Twemoji Mozilla
included, where GTK 3's own chooser stays empty.

- search by name and keywords, in the desktop's language and in English
  (GTK's emoji data);
- sections, recently used ones (shared with GTK's chooser);
- Ω at the bottom: symbols that are not emoji, with English and Russian names:
  arrows, math, fractions and indices, Greek letters, currencies, typography
  (« » — … ™ № °), box drawing, shapes, signs (✓ ⌘ ⚠), cards, notes and
  chess. Any installed font that has them draws them; they go in as text;
- the hand by the search: skin tone for all emoji that have tones; right click
  (or the Menu key, or a long press) on one emoji: its own tone;
- Ctrl+wheel, Ctrl+plus/minus/0 or the two buttons by the search: size,
  kept with the tone in `~/.config/emojipicker.conf`;
- keyboard: type to search (the search has the focus), Enter picks the first
  found; Down goes to the emoji, the arrows move between them across sections
  (Up from the top: back to the search), Enter or Space picks; typing on the
  emoji goes on in the search; Esc empties the search, then closes;
- 📌 at the bottom keeps the window open to pick several: each one is added
  to a line there, and the clipboard holds the whole line (it can be edited,
  ✕ clears it). Kept in `~/.config/emojipicker.conf`.

After a pick the window closes, and the program waits in the background
until something else is copied: on X11 a clipboard lasts only as long as
its owner runs (like `xclip`). A clipboard manager also gets a copy.

```sh
emoji-picker            # copy to the clipboard
emoji-picker --type     # type it into the window that had the focus
emoji-picker --print    # print it, for scripts; exit status 1 if closed without one
```

One program runs at a time. Started again, it shows its window, or hides it
when the window is in front: bind `emoji-picker --type` to a key, and the
same key opens and closes it. `--print` always shows the window and gets the
emoji. (Needs a D-Bus session, as usual; without one each start is on its own.)

`--type` uses `xdotool` (X11) or `wtype` (Wayland) when installed, else the
emoji goes to the clipboard. With 📌 down, the line is typed when the window
is closed (Esc).

Needs GTK 3 only. An emoji font (noto-fonts-emoji, ttf-twemoji-mozilla...)
is needed to see emoji at all.

The chooser is `emojipicker.c` with `emojisymbols.h`, the same files as in
l3afpad (Edit -> Insert Emoji); keep the copies the same.

## Build

```sh
make && sudo make install    # PREFIX=/usr by default
```

Arch Linux: `PKGBUILD` here builds `emoji-picker-git` from
https://github.com/sfs-pra/emoji-picker (`makepkg -si`).

GPL-2.0-or-later.

---

# emoji-picker (по-русски)

Маленькое окно GTK 3 для выбора эмодзи: выбранное попадает в буфер обмена
(или с `--print` в стандартный вывод). Работает с любым шрифтом эмодзи, в том
числе с Twemoji Mozilla, с которым окно выбора GTK 3 пустое.

- поиск по названию и ключевым словам на языке системы и по-английски, разделы,
  недавние;
- Ω внизу: символы, которые не эмодзи, с русскими и английскими названиями:
  стрелки, математика, дроби и индексы, греческие буквы, валюты, типографика
  (« » — … ™ № °), рамки, фигуры, знаки (✓ ⌘ ⚠), карты, ноты, шахматы.
  Рисует любой установленный шрифт, где они есть; вставляются как текст;
- рука у поиска: оттенок кожи для всех эмодзи; правая кнопка на эмодзи: его
  собственный оттенок;
- Ctrl+колесо, Ctrl+плюс/минус/0 или кнопки у поиска: размер;
- клавиатура: сразу печатайте для поиска, Enter выбирает первое найденное;
  стрелка вниз — к эмодзи, стрелки ходят по ним и между разделами (вверх с
  первой строки — обратно в поиск), Enter или пробел выбирает; набор букв на
  эмодзи продолжает поиск; Esc сначала очищает поиск, потом закрывает;
- 📌 внизу: окно не закрывается, можно выбрать несколько. Каждое выбранное
  добавляется в строку внизу, в буфере обмена вся строка (её можно править,
  ✕ очищает). Запоминается.

`emoji-picker --type` набирает выбранное в окно, где был фокус (нужен
`xdotool`, под Wayland `wtype`); `--print` печатает. Запускается одна копия:
повторный запуск показывает окно или прячет его, если оно впереди, так что
одна горячая клавиша и открывает, и закрывает.

После выбора окно закрывается, а программа ждёт в фоне, пока не скопируют
что-то другое: в X11 буфер обмена живёт, пока работает его владелец.
