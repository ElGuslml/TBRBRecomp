# Game files

Put the files of your own copy of **The Beatles: Rock Band (Xbox 360)** here, so that this file exists:

```
assets/default.xex
```

The whole disc content goes in this folder. Extract it from your disc or ISO with
[extract-xiso](https://github.com/XboxDev/extract-xiso/releases).

The build needs `default.xex` (the code is recompiled from it); the game needs everything else.
The expected executable has CRC32 `9D29FC2C` (11,350,016 bytes, title ID `454108B1`); `TBRBRecomp.exe`
warns at startup if yours is different.

Nothing in this folder is tracked by git.
