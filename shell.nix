{ pkgs ? import <nixpkgs> {} }:
pkgs.mkShell {
  nativeBuildInputs = [ pkgs.cmake pkgs.pkg-config pkgs.gdb ];
  buildInputs = [ pkgs.libedit pkgs.cmocka ];
}
