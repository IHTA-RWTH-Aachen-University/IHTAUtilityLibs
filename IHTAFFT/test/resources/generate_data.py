from pathlib import Path

import numpy as np

# get the current script dir
script_dir = Path(__file__).parent


def generate_data():
    num_samples = 512

    input_data = np.sin(np.linspace(0, 6 * np.pi, num_samples))
    input_data += np.sin(np.linspace(0, 6 * np.pi, num_samples) * 3) * 0.5
    input_data += np.random.uniform(-5, 5, num_samples)

    np.savetxt(script_dir / "input_data.txt", input_data)

    complex_input_data = input_data + 1j * np.random.uniform(-5, 5, num_samples)

    np.savetxt(script_dir / "complex_input_data.txt", complex_input_data)

    fft_result = np.fft.fft(input_data)
    np.savetxt(script_dir / "fft_result.txt", fft_result)

    complex_fft_result = np.fft.fft(complex_input_data)
    np.savetxt(script_dir / "complex_fft_result.txt", complex_fft_result)

    ifft_result = np.fft.ifft(input_data)
    np.savetxt(script_dir / "ifft_result.txt", ifft_result)

    complex_ifft_result = np.fft.ifft(complex_input_data)
    np.savetxt(script_dir / "complex_ifft_result.txt", complex_ifft_result)

    rfft_result = np.fft.rfft(input_data)
    np.savetxt(script_dir / "rfft_result.txt", rfft_result)

    irfft_result = np.fft.irfft(complex_fft_result)
    np.savetxt(script_dir / "irfft_result.txt", irfft_result)


if __name__ == "__main__":
    generate_data()
