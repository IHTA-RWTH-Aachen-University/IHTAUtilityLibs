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

namespace IHTA
{
	struct FFT
	{
	public:
		template<typename T>
		static void fft( const std::vector<std::complex<T>>& input, std::vector<std::complex<T>>& output )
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

		template<typename T>
		static std::vector<std::complex<T>> fft( const std::vector<std::complex<T>>& input )
		{
			std::vector<std::complex<T>> output( input.size( ) );
			fft( input, output );
			return output;
		}

		template<typename T>
		static void fft( const std::vector<T>& input, std::vector<std::complex<T>>& output )
		{
			std::vector<std::complex<T>> complex_input( input.size( ) );
			std::transform( input.begin( ), input.end( ), complex_input.begin( ), []( T value ) { return std::complex<T>( value, 0 ); } );
			fft( complex_input, output );
		}

		template<typename T>
		static std::vector<std::complex<T>> fft( const std::vector<T>& input )
		{
			std::vector<std::complex<T>> output( input.size( ) );
			fft( input, output );
			return output;
		}

		template<typename T>
		static void ifft( const std::vector<std::complex<T>>& input, std::vector<std::complex<T>>& output )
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

		template<typename T>
		static std::vector<std::complex<T>> ifft( const std::vector<std::complex<T>>& input )
		{
			std::vector<std::complex<T>> output( input.size( ) );
			ifft( input, output );
			return output;
		}

		template<typename T>
		static void ifft( const std::vector<T>& input, std::vector<std::complex<T>>& output )
		{
			// convert input to complex
			std::vector<std::complex<T>> complex_input( input.size( ) );
			std::transform( input.begin( ), input.end( ), complex_input.begin( ), []( T value ) { return std::complex<T>( value, 0 ); } );
			ifft( complex_input, output );
		}

		template<typename T>
		static std::vector<std::complex<T>> ifft( const std::vector<T>& input )
		{
			std::vector<std::complex<T>> output( input.size( ) );
			ifft( input, output );
			return output;
		}

		template<typename T>
		static void rfft( const std::vector<T>& input, std::vector<std::complex<T>>& output )
		{
			std::size_t size                  = input.size( );
			pocketfft::shape_t axes           = { 0 };
			pocketfft::shape_t shape          = { size };
			pocketfft::stride_t stride_input  = { sizeof( T ) };
			pocketfft::stride_t stride_output = { sizeof( std::complex<T> ) };

			pocketfft::r2c( shape, stride_input, stride_output, axes, pocketfft::FORWARD, input.data( ), output.data( ), static_cast<T>( 1.0 ) );
		}

		template<typename T>
		static std::vector<std::complex<T>> rfft( const std::vector<T>& input )
		{
			std::vector<std::complex<T>> output( ( input.size( ) / 2 ) + 1 );
			rfft( input, output );
			return output;
		}

		template<typename T>
		static void irfft( const std::vector<std::complex<T>>& input, std::vector<T>& output )
		{
			std::size_t size                  = output.size( );
			pocketfft::shape_t axes           = { 0 };
			pocketfft::shape_t shape          = { size };
			pocketfft::stride_t stride_input  = { sizeof( std::complex<T> ) };
			pocketfft::stride_t stride_output = { sizeof( T ) };

			pocketfft::c2r( shape, stride_input, stride_output, axes, pocketfft::BACKWARD, input.data( ), output.data( ), static_cast<T>( 1.0 / size ) );
		}

		template<typename T>
		static std::vector<T> irfft( const std::vector<std::complex<T>>& input )
		{
			std::vector<T> output( ( input.size( ) - 1 ) * 2 );
			irfft( input, output );
			return output;
		}

		template<typename T>
		static std::valarray<std::complex<T>> fft( const std::valarray<std::complex<T>>& input )
		{
			std::vector<std::complex<T>> input_vector( std::begin( input ), std::end( input ) );
			auto output_vector = fft( input_vector );
			return std::valarray<std::complex<T>>( output_vector.data( ), output_vector.size( ) );
		}

		template<typename T>
		static std::valarray<std::complex<T>> fft( const std::valarray<T>& input )
		{
			std::vector<T> input_vector( std::begin( input ), std::end( input ) );
			auto output_vector = fft( input_vector );
			return std::valarray<std::complex<T>>( output_vector.data( ), output_vector.size( ) );
		}

		template<typename T>
		static std::valarray<std::complex<T>> ifft( const std::valarray<std::complex<T>>& input )
		{
			std::vector<std::complex<T>> input_vector( std::begin( input ), std::end( input ) );
			auto output_vector = ifft( input_vector );
			return std::valarray<std::complex<T>>( output_vector.data( ), output_vector.size( ) );
		}

		template<typename T>
		static std::valarray<std::complex<T>> ifft( const std::valarray<T>& input )
		{
			std::vector<T> input_vector( std::begin( input ), std::end( input ) );
			auto output_vector = ifft( input_vector );
			return std::valarray<std::complex<T>>( output_vector.data( ), output_vector.size( ) );
		}

		template<typename T>
		static std::valarray<std::complex<T>> rfft( const std::valarray<T>& input )
		{
			std::vector<T> input_vector( std::begin( input ), std::end( input ) );
			auto output_vector = rfft( input_vector );
			return std::valarray<std::complex<T>>( output_vector.data( ), output_vector.size( ) );
		}

		template<typename T>
		static std::valarray<T> irfft( const std::valarray<std::complex<T>>& input )
		{
			std::vector<std::complex<T>> input_vector( std::begin( input ), std::end( input ) );
			auto output_vector = irfft( input_vector );
			return std::valarray<T>( output_vector.data( ), output_vector.size( ) );
		}
	};
} // namespace IHTA

#endif