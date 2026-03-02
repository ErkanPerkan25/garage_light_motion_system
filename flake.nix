{
    description = "A Nix-flake-based C/C++ development environment";

    inputs = {
        nixpkgs.url = "github:nixos/nixpkgs/nixos-25.05";
    };

    outputs = { self, nixpkgs, ... }@inputs:
        let
            system = "x86_64-linux";
            pkgs = nixpkgs.legacyPackages."${system}";
        in { 
            devShells."${system}".default = pkgs.mkShell{
                buildInputs = with pkgs; [
                    libgcc 
                    clang-tools
                    cmake
                    conan 
                    conan
                    cppcheck
                    doxygen
                    gtest
                    lcov
                    vcpkg
                    vcpkg-tool
                    zsh
                ];

                shellHook=''
                    echo "You have now entered the devShell"
                    exec zsh # Start zsh when entering the shell
                '';
            }; 
        };
}
