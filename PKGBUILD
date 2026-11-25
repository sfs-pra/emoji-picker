# Maintainer: sfslinux <sfslinux@gmail.com>
pkgname=emoji-picker
pkgver=1.3.2
pkgrel=1
pkgdesc='Pick an emoji (skin tones, search, any emoji font): copy it, type it or print it'
arch=('x86_64')
license=('GPL-2.0-or-later')
depends=('gtk3' 'fontconfig')
optdepends=('noto-fonts-emoji: an emoji font'
            'ttf-twemoji: another emoji font'
            'xdotool: --type on X11'
            'wtype: --type on Wayland')
source=(main.c emojipicker.c emojipicker.h emojisymbols.h Makefile emoji-picker.desktop README.md)
sha256sums=('15df058ee0a9ea1787258b6b8ff5667f2ce37a02de87e308e9a5e9340b64d682'
            'f530e513aa8b306892d4fdd2634f70ffc6913153ecb570d73cd867815e7dac7e'
            'f25162b611f78853dd5ddf56aef1b5e381d7fabdb7c203bc9e19f7a84d4fd588'
            '2c9c8e9a7455c7feb18add0b9a0529b7e1db8d2f57e57230b53c49c1b7854cea'
            '2d4de327cf34f255c1277f7fce0d654b1a7b76bfecee4a973dddcb32150ea60a'
            'a505c6699f3b6ae96618244630734734e302aa9f2bfdb1f99405f72271793b2a'
            '977a22efd79951d3663bf88506560f6e5f803e78fef5cc7ce15947e52e608d4f')

build() {
  make -C "$srcdir"
}

package() {
  make -C "$srcdir" DESTDIR="$pkgdir" PREFIX=/usr install
  install -Dm644 "$srcdir/README.md" "$pkgdir/usr/share/doc/$pkgname/README.md"
}
