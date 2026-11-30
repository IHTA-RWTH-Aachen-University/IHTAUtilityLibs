#include "test_utils.hpp"

#include <IHTA/FFT/fft.hpp>
#include <catch2/catch_all.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>
#include <numeric>

constexpr float EPSILON = 100 * std::numeric_limits<float>::epsilon( );

TEST_CASE( "IHTA::FFT/fft/vector", "[IHTAFFT][fft][vector][PrioHigh]" )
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
		compare_vectors( expected_fft_result_real, fft_result_real, EPSILON );
		compare_vectors( expected_fft_result_imag, fft_result_imag, EPSILON );
	}

	SECTION( "fft complex input" )
	{
		auto complex_fft_result                                 = IHTA::FFT::fft( complex_input_data );
		auto [complex_fft_result_real, complex_fft_result_imag] = split_complex_vector( complex_fft_result );
		compare_vectors( expected_complex_fft_result_real, complex_fft_result_real, EPSILON );
		compare_vectors( expected_complex_fft_result_imag, complex_fft_result_imag, EPSILON );
	}

	SECTION( "ifft real input" )
	{
		auto ifft_result                          = IHTA::FFT::ifft( input_data );
		auto [ifft_result_real, ifft_result_imag] = split_complex_vector( ifft_result );
		compare_vectors( expected_ifft_result_real, ifft_result_real, EPSILON );
		compare_vectors( expected_ifft_result_imag, ifft_result_imag, EPSILON );
	}

	SECTION( "ifft complex input" )
	{
		auto complex_ifft_result                                  = IHTA::FFT::ifft( complex_input_data );
		auto [complex_ifft_result_real, complex_ifft_result_imag] = split_complex_vector( complex_ifft_result );
		compare_vectors( expected_complex_ifft_result_real, complex_ifft_result_real, EPSILON );
		compare_vectors( expected_complex_ifft_result_imag, complex_ifft_result_imag, EPSILON );
	}

	SECTION( "rfft" )
	{
		auto rfft_result                          = IHTA::FFT::rfft( input_data );
		auto [rfft_result_real, rfft_result_imag] = split_complex_vector( rfft_result );
		compare_vectors( expected_rfft_result_real, rfft_result_real, EPSILON );
		compare_vectors( expected_rfft_result_imag, rfft_result_imag, EPSILON );
	}

	SECTION( "irfft" )
	{
		auto irfft_result = IHTA::FFT::irfft( complex_input_data );
		compare_vectors( expected_irfft_result, irfft_result, EPSILON );
	}
}

TEST_CASE( "IHTA::FFT/fft/valarray", "[IHTAFFT][fft][valarray][PrioHigh]" )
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
		compare_vectors( expected_fft_result_real, fft_result_real, EPSILON );
		compare_vectors( expected_fft_result_imag, fft_result_imag, EPSILON );
	}

	SECTION( "fft complex input" )
	{
		auto complex_fft_result = IHTA::FFT::fft( valarray_complex_input_data );
		auto [complex_fft_result_real, complex_fft_result_imag] =
		    split_complex_vector( std::vector<std::complex<float>> { std::begin( complex_fft_result ), std::end( complex_fft_result ) } );
		compare_vectors( expected_complex_fft_result_real, complex_fft_result_real, EPSILON );
		compare_vectors( expected_complex_fft_result_imag, complex_fft_result_imag, EPSILON );
	}

	SECTION( "ifft real input" )
	{
		auto ifft_result                          = IHTA::FFT::ifft( valarray_input_data );
		auto [ifft_result_real, ifft_result_imag] = split_complex_vector( std::vector<std::complex<float>> { std::begin( ifft_result ), std::end( ifft_result ) } );
		compare_vectors( expected_ifft_result_real, ifft_result_real, EPSILON );
		compare_vectors( expected_ifft_result_imag, ifft_result_imag, EPSILON );
	}

	SECTION( "ifft complex input" )
	{
		auto complex_ifft_result = IHTA::FFT::ifft( valarray_complex_input_data );
		auto [complex_ifft_result_real, complex_ifft_result_imag] =
		    split_complex_vector( std::vector<std::complex<float>> { std::begin( complex_ifft_result ), std::end( complex_ifft_result ) } );
		compare_vectors( expected_complex_ifft_result_real, complex_ifft_result_real, EPSILON );
		compare_vectors( expected_complex_ifft_result_imag, complex_ifft_result_imag, EPSILON );
	}

	SECTION( "rfft" )
	{
		auto rfft_result                          = IHTA::FFT::rfft( valarray_input_data );
		auto [rfft_result_real, rfft_result_imag] = split_complex_vector( std::vector<std::complex<float>> { std::begin( rfft_result ), std::end( rfft_result ) } );
		compare_vectors( expected_rfft_result_real, rfft_result_real, EPSILON );
		compare_vectors( expected_rfft_result_imag, rfft_result_imag, EPSILON );
	}

	SECTION( "irfft" )
	{
		auto irfft_result = IHTA::FFT::irfft( valarray_complex_input_data );
		compare_vectors( expected_irfft_result, std::vector<float> { std::begin( irfft_result ), std::end( irfft_result ) }, EPSILON );
	}
}

TEST_CASE( "IHTA::FFT/fft/raw_ptr", "[IHTAFFT][fft][raw_ptr][PrioHigh]" )
{
	auto input_data         = read_data_file<float>( "input_data.txt" );
	auto complex_input_data = read_complex_data_file<float>( "complex_input_data.txt" );

	auto [expected_complex_fft_result_real, expected_complex_fft_result_imag]   = split_complex_vector( read_complex_data_file<float>( "complex_fft_result.txt" ) );
	auto [expected_complex_ifft_result_real, expected_complex_ifft_result_imag] = split_complex_vector( read_complex_data_file<float>( "complex_ifft_result.txt" ) );

	auto [expected_fft_result_real, expected_fft_result_imag]   = split_complex_vector( read_complex_data_file<float>( "fft_result.txt" ) );
	auto [expected_ifft_result_real, expected_ifft_result_imag] = split_complex_vector( read_complex_data_file<float>( "ifft_result.txt" ) );

	auto [expected_rfft_result_real, expected_rfft_result_imag] = split_complex_vector( read_complex_data_file<float>( "rfft_result.txt" ) );
	auto expected_irfft_result                                  = read_data_file<float>( "irfft_result.txt" );

	SECTION( "rfft" )
	{
		std::vector<std::complex<float>> rfft_result( ( input_data.size( ) / 2 ) + 1, std::complex<float>( 0, 0 ) );
		IHTA::FFT::rfft( input_data.data( ), rfft_result.data( ), input_data.size( ) );
		auto [rfft_result_real, rfft_result_imag] = split_complex_vector( rfft_result );
		compare_vectors( expected_rfft_result_real, rfft_result_real, EPSILON );
		compare_vectors( expected_rfft_result_imag, rfft_result_imag, EPSILON );
	}

	SECTION( "irfft" )
	{
		std::vector<float> irfft_result( ( complex_input_data.size( ) - 1 ) * 2, 0.f );
		IHTA::FFT::irfft( complex_input_data.data( ), irfft_result.data( ), irfft_result.size( ) );
		compare_vectors( expected_irfft_result, irfft_result, EPSILON );
	}
}

TEST_CASE( "IHTA::FFT/fft/exception", "[IHTAFFT][fft][exception][PrioHigh]" )
{
	auto input_data      = read_data_file<float>( "input_data.txt" );
	auto to_small_output = std::vector<std::complex<float>>( input_data.size( ) - 1 );

	SECTION( "fft" )
	{
		REQUIRE_THROWS_AS( IHTA::FFT::fft( input_data, to_small_output ), std::invalid_argument );
	}

	SECTION( "ifft" )
	{
		REQUIRE_THROWS_AS( IHTA::FFT::ifft( input_data, to_small_output ), std::invalid_argument );
	}
}

TEST_CASE( "IHTA::FFT/fft/identity", "[IHTAFFT][fft][exception][PrioHigh]" )
{
	std::vector<float> input_data( 10 );
	std::iota( input_data.begin( ), input_data.end( ), 0.f );

	SECTION( "fft -> ifft" )
	{
		const auto fft_result  = IHTA::FFT::fft( input_data );
		const auto ifft_result = IHTA::FFT::ifft( fft_result );

		const auto [ifft_result_real, ifft_result_imag] = split_complex_vector( ifft_result );
		compare_vectors( input_data, ifft_result_real, EPSILON );
		compare_vectors( std::vector<float>( input_data.size( ), 0 ), ifft_result_imag, EPSILON );
	}

	SECTION( "rfft -> irfft" )
	{
		const auto rfft_result  = IHTA::FFT::rfft( input_data );
		const auto irfft_result = IHTA::FFT::irfft( rfft_result );

		compare_vectors( input_data, irfft_result, EPSILON );
	}
}