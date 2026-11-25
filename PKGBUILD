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
sha256sums=('bdce1f83deb806450965c3bfa4693009147bb1034688b0106cc5e8bd0b21ab29'
            '5725e4ac853b7030e98716338d29863c7fa80a53c06d7bf63284990545514b23'
            '3dff99dcfb71076f542d9681265096449ad6d9e999e513bfd563719dff5f049d'
            'd8e2ff2a7dc28c1d5e284e0a107a4332824de4a2ccb8fcb3a9b1565b9c36f42f'
            '6d36364a19ac6e7f4ea6106756b39ac3955897f5b1183e120e40a719e05a14b9'
            '16456699d8bc9c65971655d6f53f66fade47fee8db6ec22fe8fac3018953cc47')

build() {
  make -C "$srcdir"
}

package() {
  make -C "$srcdir" DESTDIR="$pkgdir" PREFIX=/usr install
  install -Dm644 "$srcdir/README.md" "$pkgdir/usr/share/doc/$pkgname/README.md"
}
