/**
 * \file fft.hpp
 * \brief Main header file for the IHTA FFT library.
 * \author Pascal Palenda ppa@akustik.rwth-aachen.de
 * \copyright
 * Copyright 2023-2024 Institute for Hearing Technology and Acoustics (IHTA) RWTH Aachen University
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#ifndef INCLUDE_WATCHER_IHTA_FFT
#define INCLUDE_WATCHER_IHTA_FFT

#include "pocketfft_hdronly.h"

#include <complex>
#include <type_traits>
#include <valarray>
#include <vector>

///
/// \brief Namespace containing all methods IHTA Instrumentation library.
///
/// IHTA FFT is a thin wrapper around the pocketfft library.
/// It provides a simple interface to perform Fast Fourier Transforms (FFT) and Inverse Fast Fourier Transforms (IFFT).
/// The library supports complex-to-complex, real-to-complex, and complex-to-real FFTs.
/// The interface mimics the one of the numpy.fft library.
/// \note In its current state, the library does not support changing the normalization of the FFTs.
///
namespace IHTA::FFT
{
	///
	/// \brief Perform a Fast Fourier Transform (FFT) on the input data.
	///
	/// The input and output containers must have the same size.
	///
	/// This function performs a complex-to-complex FFT on the input data.
	/// No normalization is applied.
	/// \tparam T underlying number type.
	/// \param[in] input the input data to transform.
	/// \param[out] output the result of the transform.
	///
	template<typename T>
	void fft( const std::vector<std::complex<T>>& input, std::vector<std::complex<T>>& output )
	{
		if( input.size( ) != output.size( ) )
		{
			throw std::invalid_argument( "Input and output containers must have the same size." );
		}

		std::size_t size           = input.size( );
		pocketfft::shape_t axes    = { 0 };
		pocketfft::shape_t shape   = { size };
		pocketfft::stride_t stride = { sizeof( std::complex<T> ) };

		pocketfft::c2c( shape, stride, stride, axes, pocketfft::FORWARD, input.data( ), output.data( ), static_cast<T>( 1.0 ) );
	}

	///
	/// \brief Perform a Fast Fourier Transform (FFT) on the input data.
	///
	/// The input and output containers must have the same size.
	///
	/// This function performs a complex-to-complex FFT on the input data.
	/// No normalization is applied.
	/// \tparam T underlying number type.
	/// \param input the input data to transform.
	/// \return the result of the transform.
	///
	template<typename T>
	std::vector<std::complex<T>> fft( const std::vector<std::complex<T>>& input )
	{
		std::vector<std::complex<T>> output( input.size( ) );
		fft( input, output );
		return output;
	}

	///
	/// \brief Perform a Fast Fourier Transform (FFT) on the input data.
	///
	/// The input and output containers must have the same size.
	///
	/// This function performs a complex-to-complex FFT on the input data.
	/// No normalization is applied.
	/// This overload accepts real input data and converts it to complex numbers before performing the FFT.
	/// \tparam T underlying number type.
	/// \param[in] input the input data to transform.
	/// \param[out] output the result of the transform.
	///
	template<typename T>
	void fft( const std::vector<T>& input, std::vector<std::complex<T>>& output )
	{
		std::vector<std::complex<T>> complex_input( input.size( ) );
		std::transform( input.begin( ), input.end( ), complex_input.begin( ), []( T value ) { return std::complex<T>( value, 0 ); } );
		fft( complex_input, output );
	}

	///
	/// \brief Perform a Fast Fourier Transform (FFT) on the input data.
	///
	/// The input and output containers must have the same size.
	///
	/// This function performs a complex-to-complex FFT on the input data.
	/// No normalization is applied.
	/// This overload accepts real input data and converts it to complex numbers before performing the FFT.
	/// \tparam T underlying number type.
	/// \param input the input data to transform.
	/// \return the result of the transform.
	///
	template<typename T>
	std::vector<std::complex<T>> fft( const std::vector<T>& input )
	{
		std::vector<std::complex<T>> output( input.size( ) );
		fft( input, output );
		return output;
	}

	///
	/// \brief Perform an Inverse Fast Fourier Transform (IFFT) on the input data.
	///
	/// The input and output containers must have the same size.
	///
	/// This function performs a complex-to-complex IFFT on the input data.
	/// `1/N` is applied as a normalization factor.
	/// \tparam T underlying number type.
	/// \param[in] input the input data to transform.
	/// \param[out] output the result of the transform.
	///
	template<typename T>
	void ifft( const std::vector<std::complex<T>>& input, std::vector<std::complex<T>>& output )
	{
		if( input.size( ) != output.size( ) )
		{
			throw std::invalid_argument( "Input and output containers must have the same size." );
		}

		std::size_t size           = input.size( );
		pocketfft::shape_t axes    = { 0 };
		pocketfft::shape_t shape   = { size };
		pocketfft::stride_t stride = { sizeof( std::complex<T> ) };

		pocketfft::c2c( shape, stride, stride, axes, pocketfft::BACKWARD, input.data( ), output.data( ), static_cast<T>( 1. / size ) );
	}

	///
	/// \brief Perform an Inverse Fast Fourier Transform (IFFT) on the input data.
	///
	/// The input and output containers must have the same size.
	///
	/// This function performs a complex-to-complex IFFT on the input data.
	/// `1/N` is applied as a normalization factor.
	/// \tparam T underlying number type.
	/// \param input the input data to transform.
	/// \return the result of the transform.
	template<typename T>
	std::vector<std::complex<T>> ifft( const std::vector<std::complex<T>>& input )
	{
		std::vector<std::complex<T>> output( input.size( ) );
		ifft( input, output );
		return output;
	}

	///
	/// \brief Perform an Inverse Fast Fourier Transform (IFFT) on the input data.
	///
	/// The input and output containers must have the same size.
	///
	/// This function performs a complex-to-complex IFFT on the input data.
	/// `1/N` is applied as a normalization factor.
	/// This overload accepts real input data and converts it to complex numbers before performing the IFFT.
	/// \tparam T underlying number type.
	/// \param[in] input the input data to transform.
	/// \param[out] output the result of the transform.
	///
	template<typename T>
	void ifft( const std::vector<T>& input, std::vector<std::complex<T>>& output )
	{
		// convert input to complex
		std::vector<std::complex<T>> complex_input( input.size( ) );
		std::transform( input.begin( ), input.end( ), complex_input.begin( ), []( T value ) { return std::complex<T>( value, 0 ); } );
		ifft( complex_input, output );
	}

	///
	/// \brief Perform an Inverse Fast Fourier Transform (IFFT) on the input data.
	///
	/// The input and output containers must have the same size.
	///
	/// This function performs a complex-to-complex IFFT on the input data.
	/// `1/N` is applied as a normalization factor.
	/// This overload accepts real input data and converts it to complex numbers before performing the IFFT.
	/// \tparam T underlying number type.
	/// \param input the input data to transform.
	/// \return the result of the transform.
	///
	template<typename T>
	std::vector<std::complex<T>> ifft( const std::vector<T>& input )
	{
		std::vector<std::complex<T>> output( input.size( ) );
		ifft( input, output );
		return output;
	}

	///
	/// \brief Perform a Real Fast Fourier Transform (RFFT) on the input data.
	///
	/// This function performs a real-to-complex FFT on the input data.
	/// No normalization is applied.
	/// \tparam T underlying number type.
	/// \param[in] input the input data to transform.
	/// \param[out] output the result of the transform.
	///
	template<typename T>
	void rfft( const std::vector<T>& input, std::vector<std::complex<T>>& output )
	{
		std::size_t size                  = input.size( );
		pocketfft::shape_t axes           = { 0 };
		pocketfft::shape_t shape          = { size };
		pocketfft::stride_t stride_input  = { sizeof( T ) };
		pocketfft::stride_t stride_output = { sizeof( std::complex<T> ) };

		pocketfft::r2c( shape, stride_input, stride_output, axes, pocketfft::FORWARD, input.data( ), output.data( ), static_cast<T>( 1.0 ) );
	}

	///
	/// \brief Perform a Real Fast Fourier Transform (RFFT) on the input data.
	///
	/// This function performs a real-to-complex FFT on the input data.
	/// No normalization is applied.
	/// \tparam T underlying number type.
	/// \param input the input data to transform.
	/// \return the result of the transform.
	///
	template<typename T>
	std::vector<std::complex<T>> rfft( const std::vector<T>& input )
	{
		std::vector<std::complex<T>> output( ( input.size( ) / 2 ) + 1 );
		rfft( input, output );
		return output;
	}

	///
	/// \brief Perform an Inverse Real Fast Fourier Transform (IRFFT) on the input data.
	///
	/// This function performs a complex-to-real IFFT on the input data.
	/// `1/N` is applied as a normalization factor.
	/// \tparam T underlying number type.
	/// \param[in] input the input data to transform.
	/// \param[out] output the result of the transform.
	///
	template<typename T>
	void irfft( const std::vector<std::complex<T>>& input, std::vector<T>& output )
	{
		std::size_t size                  = output.size( );
		pocketfft::shape_t axes           = { 0 };
		pocketfft::shape_t shape          = { size };
		pocketfft::stride_t stride_input  = { sizeof( std::complex<T> ) };
		pocketfft::stride_t stride_output = { sizeof( T ) };

		pocketfft::c2r( shape, stride_input, stride_output, axes, pocketfft::BACKWARD, input.data( ), output.data( ), static_cast<T>( 1.0 / size ) );
	}

	///
	/// \brief Perform an Inverse Real Fast Fourier Transform (IRFFT) on the input data.
	///
	/// This function performs a complex-to-real IFFT on the input data.
	/// `1/N` is applied as a normalization factor.
	/// \tparam T underlying number type.
	/// \param input the input data to transform.
	/// \return the result of the transform.
	///
	template<typename T>
	std::vector<T> irfft( const std::vector<std::complex<T>>& input )
	{
		std::vector<T> output( ( input.size( ) - 1 ) * 2 );
		irfft( input, output );
		return output;
	}

	///
	/// \brief Perform a Fast Fourier Transform (FFT) on the input data.
	///
	/// The input and output containers must have the same size.
	///
	/// This function performs a complex-to-complex FFT on the input data.
	/// No normalization is applied.
	/// This is a convenience function that accepts a std::valarray as input.
	/// This is not efficient as it requires copying the data to a std::vector.
	/// \tparam T underlying number type.
	/// \param input the input data to transform.
	/// \return the result of the transform.
	///
	template<typename T>
	std::valarray<std::complex<T>> fft( const std::valarray<std::complex<T>>& input )
	{
		std::vector<std::complex<T>> input_vector( std::begin( input ), std::end( input ) );
		auto output_vector = fft( input_vector );
		return std::valarray<std::complex<T>>( output_vector.data( ), output_vector.size( ) );
	}

	///
	/// \brief Perform a Fast Fourier Transform (FFT) on the input data.
	///
	/// The input and output containers must have the same size.
	///
	/// This function performs a complex-to-complex FFT on the input data.
	/// No normalization is applied.
	/// This overload accepts real input data and converts it to complex numbers before performing the FFT.
	/// This is a convenience function that accepts a std::valarray as input.
	/// This is not efficient as it requires copying the data to a std::vector.
	/// \tparam T underlying number type.
	/// \param input the input data to transform.
	/// \return the result of the transform.
	///
	template<typename T>
	std::valarray<std::complex<T>> fft( const std::valarray<T>& input )
	{
		std::vector<T> input_vector( std::begin( input ), std::end( input ) );
		auto output_vector = fft( input_vector );
		return std::valarray<std::complex<T>>( output_vector.data( ), output_vector.size( ) );
	}

	///
	/// \brief Perform an Inverse Fast Fourier Transform (IFFT) on the input data.
	///
	/// The input and output containers must have the same size.
	///
	/// This function performs a complex-to-complex IFFT on the input data.
	/// `1/N` is applied as a normalization factor.
	/// This is a convenience function that accepts a std::valarray as input.
	/// This is not efficient as it requires copying the data to a std::vector.
	/// \tparam T underlying number type.
	/// \param input the input data to transform.
	/// \return the result of the transform.
	///
	template<typename T>
	std::valarray<std::complex<T>> ifft( const std::valarray<std::complex<T>>& input )
	{
		std::vector<std::complex<T>> input_vector( std::begin( input ), std::end( input ) );
		auto output_vector = ifft( input_vector );
		return std::valarray<std::complex<T>>( output_vector.data( ), output_vector.size( ) );
	}

	///
	/// \brief Perform an Inverse Fast Fourier Transform (IFFT) on the input data.
	///
	/// The input and output containers must have the same size.
	///
	/// This function performs a complex-to-complex IFFT on the input data.
	/// `1/N` is applied as a normalization factor.
	/// This overload accepts real input data and converts it to complex numbers before performing the IFFT.
	/// This is a convenience function that accepts a std::valarray as input.
	/// This is not efficient as it requires copying the data to a std::vector.
	/// \tparam T underlying number type.
	/// \param input the input data to transform.
	/// \return the result of the transform.
	///
	template<typename T>
	std::valarray<std::complex<T>> ifft( const std::valarray<T>& input )
	{
		std::vector<T> input_vector( std::begin( input ), std::end( input ) );
		auto output_vector = ifft( input_vector );
		return std::valarray<std::complex<T>>( output_vector.data( ), output_vector.size( ) );
	}

	///
	/// \brief Perform a Real Fast Fourier Transform (RFFT) on the input data.
	///
	/// This function performs a real-to-complex FFT on the input data.
	/// No normalization is applied.
	/// This is a convenience function that accepts a std::valarray as input.
	/// This is not efficient as it requires copying the data to a std::vector.
	/// \tparam T underlying number type.
	/// \param input the input data to transform.
	/// \return the result of the transform.
	///
	template<typename T>
	std::valarray<std::complex<T>> rfft( const std::valarray<T>& input )
	{
		std::vector<T> input_vector( std::begin( input ), std::end( input ) );
		auto output_vector = rfft( input_vector );
		return std::valarray<std::complex<T>>( output_vector.data( ), output_vector.size( ) );
	}

	///
	/// \brief Perform an Inverse Real Fast Fourier Transform (IRFFT) on the input data.
	///
	/// This function performs a complex-to-real IFFT on the input data.
	/// `1/N` is applied as a normalization factor.
	/// This is a convenience function that accepts a std::valarray as input.
	/// This is not efficient as it requires copying the data to a std::vector.
	/// \tparam T underlying number type.
	/// \param input the input data to transform.
	/// \return the result of the transform.
	///
	template<typename T>
	std::valarray<T> irfft( const std::valarray<std::complex<T>>& input )
	{
		std::vector<std::complex<T>> input_vector( std::begin( input ), std::end( input ) );
		auto output_vector = irfft( input_vector );
		return std::valarray<T>( output_vector.data( ), output_vector.size( ) );
	}

	template<typename T>
	void rfft( const T* input, std::complex<T>* output, std::size_t size )
	{
		pocketfft::shape_t axes           = { 0 };
		pocketfft::shape_t shape          = { size };
		pocketfft::stride_t stride_input  = { sizeof( T ) };
		pocketfft::stride_t stride_output = { sizeof( std::complex<T> ) };

		pocketfft::r2c( shape, stride_input, stride_output, axes, pocketfft::FORWARD, input, output, static_cast<T>( 1.0 ) );
	}

	template<typename T>
	void irfft( const std::complex<T>* input, T* output, std::size_t size )
	{
		pocketfft::shape_t axes           = { 0 };
		pocketfft::shape_t shape          = { size };
		pocketfft::stride_t stride_input  = { sizeof( std::complex<T> ) };
		pocketfft::stride_t stride_output = { sizeof( T ) };

		pocketfft::c2r( shape, stride_input, stride_output, axes, pocketfft::BACKWARD, input, output, static_cast<T>( 1.0 / size ) );
	}
} // namespace IHTA::FFT

#endif