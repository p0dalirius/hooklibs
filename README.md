# hooklibs project

Hooking libraries to reverse binaries !

## UNIX

To make a lib

```
cd unix
./generate.py -t templates/libc.json -v
cd libs/libc/
make
```

## Windows

