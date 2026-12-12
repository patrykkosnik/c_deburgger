{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  packages = with pkgs; [
    cmake
    pkg-config
    criterion
    libedit
    cmocka
    clang-tools
    gdb
  ];

  shellHook = ''
    export CMAKE_EXPORT_COMPILE_COMMANDS=ON
  '';
}
