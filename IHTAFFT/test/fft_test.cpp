#include "test_utils.hpp"

#include <IHTA/FFT/fft.hpp>
#include <catch2/catch_all.hpp>
#include <catch2/matchers/catch_matchers_all.hpp>


TEST_CASE( "IHTA::FFT/fft", "[IHTAFFT][fft][PrioHigh]" )
{
	auto input_data         = read_data_file<float>( "input_data.txt" );
	auto complex_input_data = read_complex_data_file<float>( "complex_input_data.txt" );

	auto [expected_complex_fft_result_real, expected_complex_fft_result_imag]   = split_complex_vector( read_complex_data_file<float>( "complex_fft_result.txt" ) );
	auto [expected_complex_ifft_result_real, expected_complex_ifft_result_imag] = split_complex_vector( read_complex_data_file<float>( "complex_ifft_result.txt" ) );

	auto [expected_fft_result_real, expected_fft_result_imag]   = split_complex_vector( read_complex_data_file<float>( "fft_result.txt" ) );
	auto [expected_ifft_result_real, expected_ifft_result_imag] = split_complex_vector( read_complex_data_file<float>( "ifft_result.txt" ) );

	auto [expected_rfft_result_real, expected_rfft_result_imag] = split_complex_vector( read_complex_data_file<float>( "rfft_result.txt" ) );
	auto expected_irfft_result                                  = read_data_file<float>( "irfft_result.txt" );

	auto fft_result                         = IHTA::FFT::fft( input_data );
	auto [fft_result_real, fft_result_imag] = split_complex_vector( fft_result );
	REQUIRE_THAT( fft_result_real, Catch::Matchers::Approx( fft_result_real ) );
	REQUIRE_THAT( fft_result_imag, Catch::Matchers::Approx( fft_result_imag ) );

	auto complex_fft_result                                 = IHTA::FFT::fft( complex_input_data );
	auto [complex_fft_result_real, complex_fft_result_imag] = split_complex_vector( complex_fft_result );
	REQUIRE_THAT( complex_fft_result_real, Catch::Matchers::Approx( complex_fft_result_real ) );
	REQUIRE_THAT( complex_fft_result_imag, Catch::Matchers::Approx( complex_fft_result_imag ) );

	auto ifft_result                          = IHTA::FFT::ifft( input_data );
	auto [ifft_result_real, ifft_result_imag] = split_complex_vector( ifft_result );
	REQUIRE_THAT( ifft_result_real, Catch::Matchers::Approx( ifft_result_real ) );
	REQUIRE_THAT( ifft_result_imag, Catch::Matchers::Approx( ifft_result_imag ) );

	auto complex_ifft_result                                  = IHTA::FFT::ifft( complex_input_data );
	auto [complex_ifft_result_real, complex_ifft_result_imag] = split_complex_vector( complex_ifft_result );
	REQUIRE_THAT( complex_ifft_result_real, Catch::Matchers::Approx( complex_ifft_result_real ) );
	REQUIRE_THAT( complex_ifft_result_imag, Catch::Matchers::Approx( complex_ifft_result_imag ) );

	auto rfft_result                          = IHTA::FFT::rfft( input_data );
	auto [rfft_result_real, rfft_result_imag] = split_complex_vector( rfft_result );
	REQUIRE_THAT( rfft_result_real, Catch::Matchers::Approx( expected_rfft_result_real ) );
	REQUIRE_THAT( rfft_result_imag, Catch::Matchers::Approx( expected_rfft_result_imag ) );

	auto irfft_result = IHTA::FFT::irfft( complex_input_data );
	REQUIRE_THAT( irfft_result, Catch::Matchers::Approx( expected_irfft_result ) );
}