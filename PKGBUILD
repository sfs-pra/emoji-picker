# Maintainer: sfslinux <sfslinux@gmail.com>
pkgname=emoji-picker
pkgver=1.0
pkgrel=3
pkgdesc='Pick an emoji (with skin tones, search, any emoji font) and copy it to the clipboard'
arch=('x86_64')
license=('GPL-2.0-or-later')
depends=('gtk3')
optdepends=('noto-fonts-emoji: an emoji font'
            'ttf-twemoji: another emoji font')
source=(main.c emojipicker.c emojipicker.h Makefile emoji-picker.desktop README.md)
sha256sums=('52862c12a9bdaf9f6330aa3da9cb2c5f8fafb3361ad670e6bd6544187c2e5a51'
            'eeff88e391d6952d81a2e18a8b9fc3adb992eb4ef076b7ecd3a054ece9c577d9'
            'f25162b611f78853dd5ddf56aef1b5e381d7fabdb7c203bc9e19f7a84d4fd588'
            'd8e2ff2a7dc28c1d5e284e0a107a4332824de4a2ccb8fcb3a9b1565b9c36f42f'
            'a505c6699f3b6ae96618244630734734e302aa9f2bfdb1f99405f72271793b2a'
            '3db4938f4aee3f6f2d6b9514d3ed8559617789c54a7e09cbb66e57ba51d9271d')

build() {
  make -C "$srcdir"
}

package() {
  make -C "$srcdir" DESTDIR="$pkgdir" PREFIX=/usr install
  install -Dm644 "$srcdir/README.md" "$pkgdir/usr/share/doc/$pkgname/README.md"
}
