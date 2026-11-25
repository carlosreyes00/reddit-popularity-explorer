{
  inputs.nixpkgs.url = "github:nixos/nixpkgs";

  outputs = {
    self,
    nixpkgs,
  }: let
    pkgs = nixpkgs.legacyPackages.x86_64-linux;
  in {
    devShells.x86_64-linux.default = pkgs.mkShell {
      nativeBuildInputs = [
        pkgs.pkg-config
        pkgs.cmake
      ];
      buildInputs = with pkgs; [
        qt6.qtbase

        # this is for the shellhook portion
        qt6.wrapQtAppsHook
        makeWrapper
        bashInteractive

        gcc
        bear
      ];

      # set the environment variables that Qt apps expect
      shellHook = ''
        export CC="${pkgs.stdenv.cc}/bin/cc"
        export CXX="${pkgs.stdenv.cc}/bin/c++"

        bashdir=$(mktemp -d)
        makeWrapper "$(type -p bash)" "$bashdir/bash" "''${qtWrapperArgs[@]}"
        exec "$bashdir/bash"
      '';
    };
  };
}
