# cube

<img src="sc.png">


got bored :)

so i wrote a cube renderer in c++ that spins around in the terminal.

no graphics libraries, no opengl, just a bunch of trigonometry, perspective projection, a z-buffer, and 3 energy drinks.

took some days to understand the mathematical formula, else was easy...

## build

```bash
g++ main.cpp -o run
```

## run

```bash
./run
```

## what it does

* draws a cube
* spins the cube
* keeps spinning the cube

## how

some rotation matrices, perspective projection, and ascii characters pretending to be pixels.

## why

it seemed funny at the time and I was bored to death ;)
