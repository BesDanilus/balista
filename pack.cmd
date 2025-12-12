call build.cmd
cmake -E chdir build cpack -G WIX -C Release
