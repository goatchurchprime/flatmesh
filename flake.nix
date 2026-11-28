{
  inputs.nixpkgs.url = "github:NixOS/nixpkgs/12a55407652e04dcf2309436eb06fef0d3713ef3";

  outputs = { self, nixpkgs }:
    let
      systems = [ "x86_64-linux" "aarch64-linux" ];
      forAllSystems = nixpkgs.lib.genAttrs systems;
    in {
      packages = forAllSystems (system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
          python = pkgs.python3;
        in {
          default = python.pkgs.buildPythonPackage {
            pname = "flatmesh";
            version = "0.1.0";
            pyproject = true;
            src = self;
            dontUseCmakeConfigure = true;

            build-system = with python.pkgs; [
              pybind11
              scikit-build-core
            ];
            nativeBuildInputs = [ pkgs.cmake pkgs.ninja ];
            buildInputs = [ pkgs.eigen ];
            dependencies = [ python.pkgs.numpy ];
            nativeCheckInputs = [ python.pkgs.pytestCheckHook ];
            preBuild = ''
              rm -rf dist
            '';
            preCheck = ''
              cd tests
            '';
            pytestFlagsArray = [ "." ];
            pythonImportsCheck = [ "flatmesh" ];
          };
        });

      devShells = forAllSystems (system:
        let
          pkgs = nixpkgs.legacyPackages.${system};
          python = pkgs.python3;
          pythonEnv = python.withPackages (pythonPackages: with pythonPackages; [
            build
            numpy
            pip
            pybind11
            pytest
            scikit-build-core
          ]);
        in {
          default = pkgs.mkShell {
            packages = [
              pkgs.cmake
              pkgs.eigen
              pkgs.ninja
              pythonEnv
            ];
          };
        });
    };
}
