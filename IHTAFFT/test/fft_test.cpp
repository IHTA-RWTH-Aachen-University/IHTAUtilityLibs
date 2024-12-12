#include "test_utils.hpp"

#include <IHTA/FFT/fft.hpp>
#include <catch2/catch_all.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>


TEST_CASE( "IHTA::FFT/fft", "[IHTAFFT][fft][vector][PrioHigh]" )
{
	auto input_data         = read_data_file<float>( "input_data.txt" );
	auto complex_input_data = read_complex_data_file<float>( "complex_input_data.txt" );

	auto [expected_complex_fft_result_real, expected_complex_fft_result_imag]   = split_complex_vector( read_complex_data_file<float>( "complex_fft_result.txt" ) );
	auto [expected_complex_ifft_result_real, expected_complex_ifft_result_imag] = split_complex_vector( read_complex_data_file<float>( "complex_ifft_result.txt" ) );

	auto [expected_fft_result_real, expected_fft_result_imag]   = split_complex_vector( read_complex_data_file<float>( "fft_result.txt" ) );
	auto [expected_ifft_result_real, expected_ifft_result_imag] = split_complex_vector( read_complex_data_file<float>( "ifft_result.txt" ) );

	auto [expected_rfft_result_real, expected_rfft_result_imag] = split_complex_vector( read_complex_data_file<float>( "rfft_result.txt" ) );
	auto expected_irfft_result                                  = read_data_file<float>( "irfft_result.txt" );

	SECTION( "fft real input" )
	{
		auto fft_result                         = IHTA::FFT::fft( input_data );
		auto [fft_result_real, fft_result_imag] = split_complex_vector( fft_result );
		compare_vectors( expected_fft_result_real, fft_result_real, 200 * std::numeric_limits<float>::epsilon( ) );
		compare_vectors( expected_fft_result_imag, fft_result_imag, 200 * std::numeric_limits<float>::epsilon( ) );
	}

	SECTION( "fft complex input" )
	{
		auto complex_fft_result                                 = IHTA::FFT::fft( complex_input_data );
		auto [complex_fft_result_real, complex_fft_result_imag] = split_complex_vector( complex_fft_result );
		compare_vectors( expected_complex_fft_result_real, complex_fft_result_real, 200 * std::numeric_limits<float>::epsilon( ) );
		compare_vectors( expected_complex_fft_result_imag, complex_fft_result_imag, 200 * std::numeric_limits<float>::epsilon( ) );
	}

	SECTION( "ifft real input" )
	{
		auto ifft_result                          = IHTA::FFT::ifft( input_data );
		auto [ifft_result_real, ifft_result_imag] = split_complex_vector( ifft_result );
		compare_vectors( expected_ifft_result_real, ifft_result_real, 200 * std::numeric_limits<float>::epsilon( ) );
		compare_vectors( expected_ifft_result_imag, ifft_result_imag, 200 * std::numeric_limits<float>::epsilon( ) );
	}

	SECTION( "ifft complex input" )
	{
		auto complex_ifft_result                                  = IHTA::FFT::ifft( complex_input_data );
		auto [complex_ifft_result_real, complex_ifft_result_imag] = split_complex_vector( complex_ifft_result );
		compare_vectors( expected_complex_ifft_result_real, complex_ifft_result_real, 200 * std::numeric_limits<float>::epsilon( ) );
		compare_vectors( expected_complex_ifft_result_imag, complex_ifft_result_imag, 200 * std::numeric_limits<float>::epsilon( ) );
	}

	SECTION( "rfft" )
	{
		auto rfft_result                          = IHTA::FFT::rfft( input_data );
		auto [rfft_result_real, rfft_result_imag] = split_complex_vector( rfft_result );
		compare_vectors( expected_rfft_result_real, rfft_result_real, 200 * std::numeric_limits<float>::epsilon( ) );
		compare_vectors( expected_rfft_result_imag, rfft_result_imag, 200 * std::numeric_limits<float>::epsilon( ) );
	}

	SECTION( "irfft" )
	{
		auto irfft_result = IHTA::FFT::irfft( complex_input_data );
		compare_vectors( expected_irfft_result, irfft_result, 200 * std::numeric_limits<float>::epsilon( ) );
	}
}

TEST_CASE( "IHTA::FFT/fft", "[IHTAFFT][fft][valarray][PrioHigh]" )
{
	auto input_data         = read_data_file<float>( "input_data.txt" );
	auto complex_input_data = read_complex_data_file<float>( "complex_input_data.txt" );

	std::valarray<float> valarray_input_data( input_data.data( ), input_data.size( ) );
	std::valarray<std::complex<float>> valarray_complex_input_data( complex_input_data.data( ), complex_input_data.size( ) );

	auto [expected_complex_fft_result_real, expected_complex_fft_result_imag]   = split_complex_vector( read_complex_data_file<float>( "complex_fft_result.txt" ) );
	auto [expected_complex_ifft_result_real, expected_complex_ifft_result_imag] = split_complex_vector( read_complex_data_file<float>( "complex_ifft_result.txt" ) );

	auto [expected_fft_result_real, expected_fft_result_imag]   = split_complex_vector( read_complex_data_file<float>( "fft_result.txt" ) );
	auto [expected_ifft_result_real, expected_ifft_result_imag] = split_complex_vector( read_complex_data_file<float>( "ifft_result.txt" ) );

	auto [expected_rfft_result_real, expected_rfft_result_imag] = split_complex_vector( read_complex_data_file<float>( "rfft_result.txt" ) );
	auto expected_irfft_result                                  = read_data_file<float>( "irfft_result.txt" );

	SECTION( "fft real input" )
	{
		auto fft_result                         = IHTA::FFT::fft( valarray_input_data );
		auto [fft_result_real, fft_result_imag] = split_complex_vector( std::vector<std::complex<float>> { std::begin( fft_result ), std::end( fft_result ) } );
		compare_vectors( expected_fft_result_real, fft_result_real, 200 * std::numeric_limits<float>::epsilon( ) );
		compare_vectors( expected_fft_result_imag, fft_result_imag, 200 * std::numeric_limits<float>::epsilon( ) );
	}

	SECTION( "fft complex input" )
	{
		auto complex_fft_result = IHTA::FFT::fft( valarray_complex_input_data );
		auto [complex_fft_result_real, complex_fft_result_imag] =
		    split_complex_vector( std::vector<std::complex<float>> { std::begin( complex_fft_result ), std::end( complex_fft_result ) } );
		compare_vectors( expected_complex_fft_result_real, complex_fft_result_real, 200 * std::numeric_limits<float>::epsilon( ) );
		compare_vectors( expected_complex_fft_result_imag, complex_fft_result_imag, 200 * std::numeric_limits<float>::epsilon( ) );
	}

	SECTION( "ifft real input" )
	{
		auto ifft_result                          = IHTA::FFT::ifft( valarray_input_data );
		auto [ifft_result_real, ifft_result_imag] = split_complex_vector( std::vector<std::complex<float>> { std::begin( ifft_result ), std::end( ifft_result ) } );
		compare_vectors( expected_ifft_result_real, ifft_result_real, 200 * std::numeric_limits<float>::epsilon( ) );
		compare_vectors( expected_ifft_result_imag, ifft_result_imag, 200 * std::numeric_limits<float>::epsilon( ) );
	}

	SECTION( "ifft complex input" )
	{
		auto complex_ifft_result = IHTA::FFT::ifft( valarray_complex_input_data );
		auto [complex_ifft_result_real, complex_ifft_result_imag] =
		    split_complex_vector( std::vector<std::complex<float>> { std::begin( complex_ifft_result ), std::end( complex_ifft_result ) } );
		compare_vectors( expected_complex_ifft_result_real, complex_ifft_result_real, 200 * std::numeric_limits<float>::epsilon( ) );
		compare_vectors( expected_complex_ifft_result_imag, complex_ifft_result_imag, 200 * std::numeric_limits<float>::epsilon( ) );
	}

	SECTION( "rfft" )
	{
		auto rfft_result                          = IHTA::FFT::rfft( valarray_input_data );
		auto [rfft_result_real, rfft_result_imag] = split_complex_vector( std::vector<std::complex<float>> { std::begin( rfft_result ), std::end( rfft_result ) } );
		compare_vectors( expected_rfft_result_real, rfft_result_real, 200 * std::numeric_limits<float>::epsilon( ) );
		compare_vectors( expected_rfft_result_imag, rfft_result_imag, 200 * std::numeric_limits<float>::epsilon( ) );
	}

	SECTION( "irfft" )
	{
		auto irfft_result = IHTA::FFT::irfft( valarray_complex_input_data );
		compare_vectors( expected_irfft_result, std::vector<float> { std::begin( irfft_result ), std::end( irfft_result ) },
		                 200 * std::numeric_limits<float>::epsilon( ) );
	}
}