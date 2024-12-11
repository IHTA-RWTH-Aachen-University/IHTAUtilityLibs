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
		template<typename Container>
		struct has_data_method
		{
			template<typename T>
			static constexpr auto check( T* ) -> decltype( std::declval<const T>( ).data( ), std::true_type( ) );
			template<typename>
			static constexpr std::false_type check( ... );
			static constexpr bool value = decltype( check<Container>( nullptr ) )::value;
		};

		template<typename Container>
		static void fft( const Container& input, Container& output )
		{
			static_assert( has_data_method<Container>::value, "Container type must have a data() method." );

			if( input.size( ) != output.size( ) )
			{
				throw std::invalid_argument( "Input and output containers must have the same size." );
			}

			std::size_t size                  = input.size( );
			std::size_t axes                  = 0;
			pocketfft::shape_t shape          = { size };
			pocketfft::stride_t stride_input  = { sizeof( typename Container::value_type ) };
			pocketfft::stride_t stride_output = { sizeof( typename Container::value_type ) };

			pocketfft::c2c( shape, stride_input, stride_output, axes, false, input.data( ), output.data( ), 1.0 );
		}

		template<typename Container>
		static Container fft( const Container& input )
		{
			Container output( input.size( ) );
			fft( input, output );
			return output;
		}

		template<typename Container>
		static void ifft( const Container& input, Container& output )
		{
			static_assert( has_data_method<Container>::value, "Container type must have a data() method." );

			if( input.size( ) != output.size( ) )
			{
				throw std::invalid_argument( "Input and output containers must have the same size." );
			}

			std::size_t size                  = input.size( );
			std::size_t axes                  = 0;
			pocketfft::shape_t shape          = { size };
			pocketfft::stride_t stride_input  = { sizeof( typename Container::value_type ) };
			pocketfft::stride_t stride_output = { sizeof( typename Container::value_type ) };

			pocketfft::c2c( shape, stride_input, stride_output, axes, true, input.data( ), output.data( ), 1.0 );
		}

		template<typename Container>
		static Container ifft( const Container& input )
		{
			Container output( input.size( ) );
			ifft( input, output );
			return output;
		}

		template<typename RealContainer, typename ComplexContainer>
		static void rfft( const RealContainer& input, ComplexContainer& output )
		{
			static_assert( has_data_method<RealContainer>::value, "RealContainer type must have a data() method." );
			static_assert( has_data_method<ComplexContainer>::value, "ComplexContainer type must have a data() method." );
			static_assert( std::is_same<typename ComplexContainer::value_type, std::complex<typename RealContainer::value_type>>::value,
			               "ComplexContainer value type must be std::complex<RealContainer::value_type>." );

			std::size_t size                  = input.size( );
			pocketfft::shape_t shape          = { size };
			pocketfft::stride_t stride_input  = { sizeof( typename RealContainer::value_type ) };
			pocketfft::stride_t stride_output = { sizeof( typename ComplexContainer::value_type ) };

			pocketfft::r2c( shape, stride_input, stride_output, 0, false, input.data( ), output.data( ), 1.0 );
		}

		template<typename RealContainer, typename ComplexContainer>
		static ComplexContainer rfft( const RealContainer& input )
		{
			ComplexContainer output( ( input.size( ) / 2 ) + 1 );
			rfft( input, output );
			return output;
		}

		template<typename ComplexContainer, typename RealContainer>
		static void irfft( const ComplexContainer& input, RealContainer& output )
		{
			static_assert( has_data_method<ComplexContainer>::value, "ComplexContainer type must have a data() method." );
			static_assert( has_data_method<RealContainer>::value, "RealContainer type must have a data() method." );
			static_assert( std::is_same<typename ComplexContainer::value_type, std::complex<typename RealContainer::value_type>>::value,
			               "ComplexContainer value type must be std::complex<RealContainer::value_type>." );

			std::size_t size                  = output.size( );
			pocketfft::shape_t shape          = { size };
			pocketfft::stride_t stride_input  = { sizeof( typename ComplexContainer::value_type ) };
			pocketfft::stride_t stride_output = { sizeof( typename RealContainer::value_type ) };

			pocketfft::c2r( shape, stride_input, stride_output, 0, false, input.data( ), output.data( ), 1.0 );
		}

		template<typename ComplexContainer, typename RealContainer>
		static RealContainer irfft( const ComplexContainer& input, std::size_t output_size )
		{
			RealContainer output( output_size );
			irfft( input, output );
			return output;
		}

		template<typename T>
		static void fft( const std::valarray<std::complex<T>>& input, std::valarray<std::complex<T>>& output )
		{
			if( input.size( ) != output.size( ) )
			{
				throw std::invalid_argument( "Input and output valarrays must have the same size." );
			}

			pocketfft::shape_t shape          = { input.size( ) };
			pocketfft::stride_t stride_input  = { sizeof( std::complex<T> ) };
			pocketfft::stride_t stride_output = { sizeof( std::complex<T> ) };

			pocketfft::c2c( shape, stride_input, stride_output, 0, false, &input[0], &output[0], 1.0 );
		}

		template<typename T>
		static std::valarray<std::complex<T>> fft( const std::valarray<std::complex<T>>& input )
		{
			std::valarray<std::complex<T>> output( input.size( ) );
			fft( input, output );
			return output;
		}

		template<typename T>
		static void ifft( const std::valarray<std::complex<T>>& input, std::valarray<std::complex<T>>& output )
		{
			if( input.size( ) != output.size( ) )
			{
				throw std::invalid_argument( "Input and output valarrays must have the same size." );
			}

			pocketfft::shape_t shape          = { input.size( ) };
			pocketfft::stride_t stride_input  = { sizeof( std::complex<T> ) };
			pocketfft::stride_t stride_output = { sizeof( std::complex<T> ) };

			pocketfft::c2c( shape, stride_input, stride_output, 0, true, &input[0], &output[0], 1.0 );
		}

		template<typename T>
		static std::valarray<std::complex<T>> ifft( const std::valarray<std::complex<T>>& input )
		{
			std::valarray<std::complex<T>> output( input.size( ) );
			ifft( input, output );
			return output;
		}
	};
} // namespace IHTA

#endif