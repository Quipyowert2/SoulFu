{ pkgs ? import <nixpkgs> {},
  # `crossPkgs` is an explicit i686 (32-bit) package set. Users can override if needed.
  crossPkgs ? import <nixpkgs> { system = "i686-linux"; }
}:

let
  cross = crossPkgs;
in
cross.stdenv.mkDerivation rec {
  pname = "soulfu";
  version = "a9b0086";

  src = cross.fetchFromGitHub {
    owner = "szymor";
    repo = "soulfu";
    rev = version;
    # placeholder: run `nix-prefetch-git https://github.com/szymor/soulfu.git r2`
    # and replace this value with the real sha256.
    sha256 = "sha256-ksC3KOgpbYG4Wa3XYFSQRLmkDFvfIb7tyugWt7PBmus=";
    fetchSubmodules = true;
  };

  nativeBuildInputs = with cross; [ pkg-config ];

  # Build-time inputs: pick the 32-bit/multilib variants from `cross`.
  buildInputs = with cross; [ SDL2 SDL2_net libogg libjpeg_turbo libvorbis mesa libGL];

  # Makefile already uses -m32, but set CFLAGS/LDFLAGS to be explicit for the build environment.
  NIX_CFLAGS_COMPILE = "-m32 -march=i686 -O2 -pipe -I${cross.SDL2.dev}/include/SDL2";

  # Use the repository's Makefile: `make` builds the binary.
  buildPhase = ''
    export CFLAGS="$NIX_CFLAGS_COMPILE $CFLAGS"
    export LDFLAGS="$NIX_LDFLAGS $LDFLAGS"
    # run the project's Makefile
    make CC=${cross.stdenv.cc}/bin/gcc FLAGS="$CFLAGS"
  '';

  installPhase = ''
    mkdir -p $out/bin
    cp soulfu $out/bin/
    # copy datafiles if present so the package is self-contained
    if [ -d data ]; then
      mkdir -p $out/share/soulfu
      cp -r data $out/share/soulfu/
    fi
  '';

  meta = with cross.lib; {
    description = "SoulFu (32-bit build)";
    license = licenses.mit; # adjust if upstream uses a different license
    platforms = [ "i686-linux" ];
    maintainers = [];
  };
}
