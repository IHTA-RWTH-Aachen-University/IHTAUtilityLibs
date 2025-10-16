#include "IHTA/Directivity/directivity_SOFA.hpp"

#include <catch2/catch_test_macros.hpp>

TEST_CASE( "Load Directivity" )
{
	// @TODO: Constant for relative path? -> "./resources/"
	std::string path_to_file = "C:/Users/Tillmann/Documents/libraries/ihtautilitylibs/IHTADirectivity/tests/resources/";

	std::vector<std::string> file_names = {
		// "ITA_Dodecahedron.sofa",             // directivity 1.0!
		"mit_kemar_large_pinna.sofa",        // hrir
		"FABIAN_HRIR_measured_HATO_0.sofa",  // hrir
		"SimpleFreeFieldHRTF_1.0.sofa",      // hrtf
		"FreeFieldHRTF_2.0.sofa",            // hrtf
		// "Trumpet_modern_a4_fortissimo.sofa", // directivity 1.0!
		"FreeFieldDirectivityTF_1.1.sofa",   // directivity
		"qu_kemar_anechoic_0.5m.sofa",       // hrir
		"qu_kemar_anechoic_all.sofa"         // hrir(s)
	};

	for( size_t i = 0; i < file_names.size( ); i++ )
	{
		auto directivity = IHTA::Directivity::load_directivity( path_to_file + file_names[i] );
		CHECK( directivity != nullptr );

		IHTA::Directivity::Direction direction = { 3.6, 0 };

		auto tf = directivity->get_transfer_function( direction );
		auto ir = directivity->get_impulse_response( direction );

		// auto t = ir.value( ).time[5];
		// auto v = ir.value( ).value[5];
	}
}