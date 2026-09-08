# F3D Davilex Plugin

This allows viewing models of Davilex games like London Racers with F3D. Make sure to install it in /usr/ to make F3D able to load it.

Building can be done like this:

```
git clone https://github.com/Davilex-Reverse-Engineering/f3d-davilex.git
mkdir build && cd build
cmake -CMAKE_INSTALL_PREFIX=/usr/
make
```

Testing can be done like this:

```
f3d --load-plugins libf3d-plugin-davilex.so /path/to/d3d/file.d3d
```

Installing can be done like this from the build directory:

```
sudo make install
```

This plugin based on the [Davilex Model Converter](https://github.com/jaken525/Davilex-Model-Converter/) and is licensed under the GPL v3.
