{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  name = "sfml-cpp-env";

  # Derleme araçları
  nativeBuildInputs = with pkgs; [
    cmake
    pkg-config
    clang-tools
    pkgs.lldb
  ];

  # Kütüphaneler (Statik linkleme için hepsi gerekli)
  buildInputs = with pkgs; [
    sfml
    
    # --- OpenGL (Hatanın Çözümü) ---
    libGL
    libGLU
    
    # --- Medya ve Font ---
    freetype
    flac
    libogg
    libvorbis
    openal
    
    # --- Donanım ---
    udev
    
    # --- Pencere Yönetimi (X11) ---
    xorg.libX11
    xorg.libXrandr
    xorg.libXcursor
    xorg.libXi
    xorg.libXinerama # Çoklu monitör desteği için gerekebilir
    xorg.libXdmcp
    xorg.libXtst
  ];

  shellHook = ''
    echo "SFML Geliştirme Ortamı (v3 - Final) Başlatıldı!"
    
    # OpenGL ve SFML kütüphanelerini sisteme tanıt
    export LD_LIBRARY_PATH=${pkgs.libGL}/lib:${pkgs.libGLU}/lib:${pkgs.sfml}/lib:$LD_LIBRARY_PATH
  '';
}
