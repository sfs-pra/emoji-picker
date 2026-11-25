# Maintainer: sfslinux <sfslinux@gmail.com>
pkgname=emoji-picker
pkgver=1.3
pkgrel=1
pkgdesc='Pick an emoji (skin tones, search, any emoji font): copy it, type it or print it'
arch=('x86_64')
license=('GPL-2.0-or-later')
depends=('gtk3')
optdepends=('noto-fonts-emoji: an emoji font'
            'ttf-twemoji: another emoji font'
            'xdotool: --type on X11'
            'wtype: --type on Wayland')
source=(main.c emojipicker.c emojipicker.h emojisymbols.h Makefile emoji-picker.desktop README.md)
sha256sums=('1fab56f821977e3132eb8369f75ba1293027b84f7f59ca286e0a62f89595aeca'
            'f88f7b680fb717ade95ce540fff13b5e2bcd3bf9f66fe0897c08303be1f06d72'
            'f25162b611f78853dd5ddf56aef1b5e381d7fabdb7c203bc9e19f7a84d4fd588'
            '2c9c8e9a7455c7feb18add0b9a0529b7e1db8d2f57e57230b53c49c1b7854cea'
            '4153efee9d4b5815cde90e778283a760ef488c2fa9be843c5a49016bceefb66e'
            'a505c6699f3b6ae96618244630734734e302aa9f2bfdb1f99405f72271793b2a'
            '977a22efd79951d3663bf88506560f6e5f803e78fef5cc7ce15947e52e608d4f')

build() {
  make -C "$srcdir"
}

package() {
  make -C "$srcdir" DESTDIR="$pkgdir" PREFIX=/usr install
  install -Dm644 "$srcdir/README.md" "$pkgdir/usr/share/doc/$pkgname/README.md"
}
