# selus-math ⚡

Hi hi :)
This is my personal project where I'll practice C++ and eventually build a math library meant for physics simulations, graphics, and scientific computing! :D

I'll play from hardware, with SIMD and cache stuff and up! :]

I plan to leverage this engine for a future autograd implementation and a fluid dynamics library in library I'll work on (and other physics missions!)
🍪

## Current Position:

**Updated 12-18-2026*

Implemented Matrix and Vector objects.

Vector is uses std::vector for its data.

Matrix uses a flattened std::vector for its data :)

FFT implements cooley-tukey method as standard.
FFT in 2D applies FFT on rows, transposes, then FFT's on columns and transposes back.

*Most Recent Change*
- Implemented concepts for easier debugging and also so FFT works on Object<int> via promotion to Object<std::complex<double>> 
- The same changes no longer enforce std::complex<double> within FFT'
- fixed up test suite as fft_tests were not super meaningful.
- implemented a test comparing an fft on a vector with N^2 elements on an NxN matrix. Findings: some level of overhead but towards N = 1024, the overhead is barely noticeable :)


*Future Changes*
- Applying our library to a physics simulation such as simulating a bose einstein condensate. 
- Formalizing profiling and performance monitoring and storing the data for analysis!

𝙔𝘼𝙔! ☾.°˖✧-´♡`-
