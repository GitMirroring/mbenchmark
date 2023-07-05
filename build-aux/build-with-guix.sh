#!/bin/sh
# Copyright © 2023 Miguel Ángel Arruga Vivas <rosen644835@gmail.com>
#
# This file is part of MicroBenchmark.
#
# MicroBenchmark is free software; you can redistribute it and/or
# modify it under the terms of the GNU Lesser General Public License
# as published by the Free Software Foundation; either version 3 of
# the License, or (at your option) any later version.
#
# MicroBenchmark is distributed in the hope that it will be useful,
# but WITHOUT ANY WARRANTY; without even the implied warranty of
# MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
# Lesser General Public License for more details.
#
# You should have received a copy of the GNU Lesser General Public
# License along with MicroBenchmark.  If not, see
# <http://www.gnu.org/licenses/>.
set -e

: ${VERSION:="0.0"}
: ${ROUNDS:="1"}
: ${BUILDDIR:="$(pwd)/build"}
: ${RUN_EXAMPLES:=no}
: ${REGEN_DOC_EXAMPLES:=no}
: ${CONFIGURE_FLAGS:=""}

release_env='build-aux/guix.scm'
maint_env='build-aux/guix-maintainer.scm'
extra="--ad-hoc wget"
at_env="guix environment --pure -l ${maint_env} ${extra} --"

do_clean () {
    if [ "x${CLEAN-no}" != xno ]; then
        test -e build && chmod 755 -R build
        test -e inst && chmod 755 -R inst
        test -e .git && git clean -xfd
    fi
}

build_tarball () {
    sv="https://git.savannah.gnu.org/gitweb"

    do_clean
    time ${at_env} bash <<EOF
RUN_EXAMPLES="${RUN_EXAMPLES}"
export RUN_EXAMPLES
REGEN_DOC_EXAMPLES="${REGEN_DOC_EXAMPLES}"
export REGEN_DOC_EXAMPLES
BUILDDIR="${BUILDDIR}"
export BUILDDIR
build-aux/create-release.sh ${CONFIGURE_FLAGS}
EOF
}

arch_flag=
toolchain_flag=
guile_flag=x
build_with_guix () {
    if [ -z "${tarball}" ]; then
        guix build --file="${maint_env}" \
             ${arch_flag} \
             ${toolchain_flag} \
             ${guile_flag} \
             --with-git-url=mbenchmark="$(pwd)" \
             --keep-failed
    else
        guix build --file="${release_env}" \
             ${build_arch} \
             ${toolchain_flag} \
             ${guile_flag} \
             --with-source=mbenchmark="${tarball}" \
             --rounds="${ROUNDS}" \
             --keep-failed
    fi
}

toolchains="native"
if [ -n "${ALL_TOOLCHAINS+useall}" ]; then
    gcc_versions=""
    for v in $(seq 4 12); do
        gcc_versions="${gcc_versions} gcc-toolchain@${v}"
    done
    clang_versions=""
    for v in $(seq 6 15); do
        clang_versions="${clang_versions} clang-toolchain@${v}"
    done
    toolchains="${gcc_versions} ${clang_versions}"
fi

arch="native"
if [ -n "${ALL_ARCHITECTURES+useall}" ]; then
    arch="i586-gnu i686-linux armhf-linux"
    arch="$arch aarch64-linux x86_64-linux"
fi

guile_versions="default"
if [ -n "${ALL_GUILE+useall}" ]; then
    guile_versions="guile@2.2 guile@3.0"
fi

tarball="$1"
if [ -e "${tarball}" ]; then
    echo "Building tarball ${tarball}"
elif [ -n "${BUILD_TARBALL+yes}" ]; then
    build_tarball
    tarball="${BUILDDIR}/mbenchmark-${VERSION}.tar.gz"
elif [ "x${tarball}" != x ]; then
    echo "Provided tarball ${tarball} does not exist, building from git"
    tarball=""
fi

for guile in ${guile_versions}; do
    guile_flag="--with-input=guile=${guile}"
    if [ "x$guile" = xdefault ]; then
        guile_flag=""
    fi
    for toolchain in ${toolchains}; do
        toolchain_flag="--with-c-toolchain=mbenchmark=${toolchain}"
        if [ "x$toolchain" = xnative ]; then
            toolchain_flag=""
        fi
        for a in ${arch}; do
            build_arch="--system=$a"
            if [ "x$a" = xnative ]; then
                build_arch=
            fi
            build_with_guix
        done
    done
done
