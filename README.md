# Typing Speed Test (C)

Console-based typing speed test in standard C — no `conio.h`,
compiles with plain `gcc` on Windows, Linux and Mac.

## Run

Windows (CMD):

```
gcc typing.c -o typing.exe
typing.exe
```

Linux / Mac:

```
gcc typing.c -o typing
./typing
```

## How it works

- Shows one of 5 passages (random, or pick one: `./typing 2`)
- Press ENTER to start the timer, type the passage, press ENTER to stop
- Result: time taken, correct/wrong characters, WPM, accuracy
- Best WPM is saved in `best.txt`, so it survives between runs

## Formulas

- **WPM** = (correct characters / 5) / minutes
- **Accuracy** = (correct characters / typed characters) x 100

## Why time() and not clock()?

`clock()` counts CPU time only — waiting for you to type uses almost no CPU,
so the timer would read ~0. `time()` measures real wall-clock time, so the
result is correct.

## Viva questions

- **WPM ka formula kya hai?** (correct characters / 5) / minutes — 5 characters
  = 1 word, ye standard hai.
- **Random passage kaise milta hai?** `srand(time(NULL))` + `rand() % 5` —
  har run pe alag passage.
- **Best score kaise save hota hai?** `best.txt` file me — `fopen`/`fprintf`
  se likha, agle run pe `fscanf` se padha.
- **`fgets` kyun?** Poori line (spaces ke saath) padhne ke liye —
  `scanf("%s")` pehle space pe ruk jata hai.
