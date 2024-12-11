/**
 * \file test_utils.hpp
 * \brief Utility header for tests.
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

#ifndef INCLUDE_WATCHER_IHTA_FFT_TEST_UTILS
#define INCLUDE_WATCHER_IHTA_FFT_TEST_UTILS

#include <complex>
#include <fstream>
#include <string>
#include <vector>

template<typename T>
std::complex<T> string_to_complex( const std::string &str )
{
	T real, imag;
	char sign, j;
	std::stringstream ss( str );

	ss >> std::ws;

	ss.ignore( 1, '(' );
	ss >> real >> sign >> imag >> j;

	if( sign == '-' )
	{
		imag = -imag;
	}

	return std::complex<T>( real, imag );
}

template<typename T>
std::vector<T> read_data_file( std::string filename )
{
	filename = std::string( IHTA_TEST_RESOURCE_DIR ) + "/" + filename;

	std::vector<T> result;
	std::ifstream file( filename, std::ios::binary );

	if( !file.is_open( ) )
	{
		throw std::runtime_error( "Could not open file: " + std::string( filename ) );
	}

	T value;
	while( file >> value )
	{
		result.push_back( value );
	}

	return result;
}

template<typename T>
std::vector<std::complex<T>> read_complex_data_file( std::string filename )
{
	filename = std::string( IHTA_TEST_RESOURCE_DIR ) + "/" + filename;

	std::vector<std::complex<T>> result;
	std::ifstream file( filename, std::ios::binary );

	if( !file.is_open( ) )
	{
		throw std::runtime_error( "Could not open file: " + std::string( filename ) );
	}

	std::complex<T> value;
	std::string line;
	while( file >> line )
	{
		result.push_back( string_to_complex<T>( line ) );
	}

	return result;
}

template<typename T>
auto split_complex_vector( const std::vector<std::complex<T>> &input )
{
	std::vector<T> real;
	std::vector<T> imag;
	for( auto const &c: input )
	{
		real.push_back( c.real( ) );
		imag.push_back( c.imag( ) );
	}
	return std::make_pair( real, imag );
}

#endif // INCLUDE_WATCHER_IHTA_FFT_TEST_UTILS
