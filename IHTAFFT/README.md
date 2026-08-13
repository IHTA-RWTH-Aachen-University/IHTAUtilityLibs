# IHTA FFT

This is a thin wrapper around [pocketFFT](https://gitlab.mpcdf.mpg.de/mtr/pocketfft/-/tree/cpp?ref_type=heads) that mimics the interface of Matlab or numpy's fft functions.
It provides a simple interface to perform Fast Fourier Transforms (FFT) and Inverse Fast Fourier Transforms (IFFT).
The library supports complex-to-complex, real-to-complex, and complex-to-real FFTs.
The interface mimics the one of the numpy.fft library.

In its current state, the library does not support changing the normalization of the FFTs.