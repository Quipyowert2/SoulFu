{ pkgs ? import <nixpkgs> {},
  crossPkgs ? import <nixpkgs> { system = "i686-linux"; }
}:

let
  pkgs32 = crossPkgs;
in
pkgs32.mkShell {
  name = "soulfu-32-shell";

  buildInputs = with pkgs32; [
    SDL2
    SDL2_net
    libogg
    libvorbis
    libjpeg_turbo
    mesa
    libGL
    libX11
    libXrandr
    libXcursor
    libXfixes
    libXrender
    libXext
    alsaLib
    pulseaudio
  ];

  nativeBuildInputs = with pkgs32; [ pkg-config ];

  # Helpful environment tweaks to diagnose the window-not-opening issue.
  shellHook = ''
    echo "Entering 32-bit soulfu dev shell (i686)"
    # Prefer X11 backend for SDL; don't force DISPLAY unless you need to.
    export SDL_VIDEODRIVER=${toString pkgs32.libX11}/bin/true
    # Many SDL installs auto-detect; set to x11 explicitly for debugging
    export SDL_VIDEODRIVER=x11

    # Make sure runtime libraries are visible when running the 32-bit binary.
    export LD_LIBRARY_PATH="${pkgs32.SDL2}/${""}lib:${pkgs32.libGL}/${""}lib:${pkgs32.libX11}/${""}lib${LD_LIBRARY_PATH:+:}$LD_LIBRARY_PATH"

    echo "SDL_VIDEODRIVER=$SDL_VIDEODRIVER"
    echo "LD_LIBRARY_PATH=$LD_LIBRARY_PATH"
    echo "Run './soulfu' (or point to your built binary) to test window creation."
  '';
}
