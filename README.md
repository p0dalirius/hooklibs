# hooklibs project

Hooking libraries to reverse binaries !

## UNIX

To generate your hook library sources :

```
git clone https://github.com/p0dalirius/hooklibs/
cd unix
./generate.py -t templates/libc.json -v
cd libs/libc/
make
```

## Windows

