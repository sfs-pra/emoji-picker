# Maintainer: sfslinux <sfslinux@gmail.com>
pkgname=emoji-picker
pkgver=1.0
pkgrel=1
pkgdesc='Pick an emoji (with skin tones, search, any emoji font) and copy it to the clipboard'
arch=('x86_64')
license=('GPL-2.0-or-later')
depends=('gtk3')
optdepends=('noto-fonts-emoji: an emoji font'
            'ttf-twemoji: another emoji font')
source=(main.c emojipicker.c emojipicker.h Makefile emoji-picker.desktop README.md)
sha256sums=('SKIP' 'SKIP' 'SKIP' 'SKIP' 'SKIP' 'SKIP')

build() {
  make -C "$srcdir"
}

package() {
  make -C "$srcdir" DESTDIR="$pkgdir" PREFIX=/usr install
  install -Dm644 "$srcdir/README.md" "$pkgdir/usr/share/doc/$pkgname/README.md"
}
