# Maintainer: sfslinux <sfslinux@gmail.com>
pkgname=emoji-picker
pkgver=1.1
pkgrel=1
pkgdesc='Pick an emoji (with skin tones, search, any emoji font) and copy it to the clipboard'
arch=('x86_64')
license=('GPL-2.0-or-later')
depends=('gtk3')
optdepends=('noto-fonts-emoji: an emoji font'
            'ttf-twemoji: another emoji font')
source=(main.c emojipicker.c emojipicker.h Makefile emoji-picker.desktop README.md)
sha256sums=('26e35aed4137d08f54c83fe3586dbcc605f8664227abee0ef90b44f8b4e02a38'
            'eeff88e391d6952d81a2e18a8b9fc3adb992eb4ef076b7ecd3a054ece9c577d9'
            'f25162b611f78853dd5ddf56aef1b5e381d7fabdb7c203bc9e19f7a84d4fd588'
            'd8e2ff2a7dc28c1d5e284e0a107a4332824de4a2ccb8fcb3a9b1565b9c36f42f'
            'a505c6699f3b6ae96618244630734734e302aa9f2bfdb1f99405f72271793b2a'
            '59730aa1003d425726aef95dcf8ab15e7783d8b9eeaa29c7c29be2ab34c95a19')

build() {
  make -C "$srcdir"
}

package() {
  make -C "$srcdir" DESTDIR="$pkgdir" PREFIX=/usr install
  install -Dm644 "$srcdir/README.md" "$pkgdir/usr/share/doc/$pkgname/README.md"
}
