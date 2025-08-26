# build with:
* must change makefiles to work with windws changing `rm` --> `del`
```
mingw32-make clean
mingw32-make
```
* optionally do mingw32-make test

# run with:
```
cd ..
.\jbigkit-2.1\pbmtools\jbgtopbm.exe jbigkit-2.1\examples\ccitt1.jbg output.pbm
```

# runner
```
runner.py src\jbigkitpy\jbigkit_c_source\examples\ccitt1.jbg output.pbm
```