# Numerical Methods in C++

A menu-driven console program that implements common numerical methods and prints the intermediate steps (tables, sums and terms), not only the final answer.

## Methods

| Menu option | What it does |
|---|---|
| 1. Interpolation | Newton divided differences, with the full difference table |
| 2. Linear regression | Least-squares line `y = bx + a`, with a prediction for a given `x` |
| 3. Numerical integration | Midpoint, trapezoidal and Simpson's rules, both simple and composite |
| 4. Numerical differentiation | First and second derivatives from Newton forward and backward differences |

Integration works on six built-in functions (`x^2`, `x^4`, `sin x`, `cos x`, `e^x`, `1/(1+x^2)`) or on a polynomial you type in.

## Build and run

Needs a C++11 (or later) compiler and no other libraries.

```bash
g++ -std=c++17 -o numerical main.cpp
./numerical
```

On Windows, use `g++ -std=c++17 -o numerical.exe main.cpp`, then `.\numerical.exe`.

## Example

Integrating `x^2` from 0 to 3 with step size `h = 0.5` (the exact answer is 9):

```
Composite Midpoint Method Result = 8.937500
Composite Trapezoidal Method Result = 9.125000
Composite Simpson's Method Result = 9.000000
```

## Limitations

- Composite Simpson's rule needs an even number of subintervals; the program says so when it cannot be used.
- Differentiation needs at least 3 equally spaced points, and the second derivative uses terms up to the fifth difference.
- Interpolation expects at least one point and distinct `x` values; it does not check for this yet.
