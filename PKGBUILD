# Maintainer: sfslinux <sfslinux@gmail.com>
pkgname=emoji-picker
pkgver=1.2
pkgrel=1
pkgdesc='Pick an emoji (skin tones, search, any emoji font): copy it, type it or print it'
arch=('x86_64')
license=('GPL-2.0-or-later')
depends=('gtk3')
optdepends=('noto-fonts-emoji: an emoji font'
            'ttf-twemoji: another emoji font'
            'xdotool: --type on X11'
            'wtype: --type on Wayland')
source=(main.c emojipicker.c emojipicker.h Makefile emoji-picker.desktop README.md)
sha256sums=('7ae0bc2b39ef43b11c82fe3acaffab9d3f1a5b0c1e6b02325022f32d5d76c918'
            'eb1cda710ee84b126a83bda09254909bb61e079961035afd30a00db4be86c1a7'
            'f25162b611f78853dd5ddf56aef1b5e381d7fabdb7c203bc9e19f7a84d4fd588'
            'd8e2ff2a7dc28c1d5e284e0a107a4332824de4a2ccb8fcb3a9b1565b9c36f42f'
            'a505c6699f3b6ae96618244630734734e302aa9f2bfdb1f99405f72271793b2a'
            'cd9e5ccd3dd538fe6e5ec366c11dc7356a35e7fb586ab3cf74fca77e557486d2')

build() {
  make -C "$srcdir"
}

package() {
  make -C "$srcdir" DESTDIR="$pkgdir" PREFIX=/usr install
  install -Dm644 "$srcdir/README.md" "$pkgdir/usr/share/doc/$pkgname/README.md"
}
