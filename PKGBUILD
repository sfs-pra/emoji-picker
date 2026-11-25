# Maintainer: sfslinux <sfslinux@gmail.com>
pkgname=emoji-picker
pkgver=1.4.1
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
sha256sums=('b139ba05fcd3128deac04a5178e44a44731b70a3dddea03db518eda890f3ef2d'
            '50e96073d72abee19259b212861977a0f8108669ebb7a6b00b4340f1f5b892a5'
            'f25162b611f78853dd5ddf56aef1b5e381d7fabdb7c203bc9e19f7a84d4fd588'
            '2c9c8e9a7455c7feb18add0b9a0529b7e1db8d2f57e57230b53c49c1b7854cea'
            '2d4de327cf34f255c1277f7fce0d654b1a7b76bfecee4a973dddcb32150ea60a'
            'a505c6699f3b6ae96618244630734734e302aa9f2bfdb1f99405f72271793b2a'
            'b249c5c2b601bff8837f819a7bdf8153a324c6f743f6e12086524322770832f1')

build() {
  make -C "$srcdir"
}

package() {
  make -C "$srcdir" DESTDIR="$pkgdir" PREFIX=/usr install
  install -Dm644 "$srcdir/README.md" "$pkgdir/usr/share/doc/$pkgname/README.md"
}
