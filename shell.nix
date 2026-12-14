{ pkgs ? import <nixpkgs> {} }:

pkgs.mkShell {
  nativeBuildInputs = with pkgs; [
    cmake
    pkg-config
    clang-tools
    clang
  ];

  buildInputs = with pkgs; [
    libedit
    criterion
  ];

  shellHook = ''
    export CMAKE_EXPORT_COMPILE_COMMANDS=ON
  '';
}
