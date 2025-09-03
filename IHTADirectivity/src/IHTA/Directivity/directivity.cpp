#include "IHTA/Directivity/directivity.hpp"

#include "directivity_DAFF.hpp"
#include "directivity_SOFA.hpp"

std::unique_ptr<IHTA::Directivity::DirectivityInterface> IHTA::Directivity::load_directivity( std::filesystem::path directivity_file )
{
	std::filesystem::path ext = directivity_file.extension( );
    
	if( ext.compare( ".sofa" ) )
	{
		auto directivity = std::make_unique<IHTA::Directivity::DirectivityInterfaceSOFA>( );

		// read data using netcdf or sofa lib
		// is convention valid?

		// valid conventions:

		// IR
		// x SimpleFreeFieldHRIR v0.4 -> v1.0
		// x FreeFieldHRIR v1.0

		// TF
		// x SimpleFreeFieldHRTF v1.0
		// x FreeFieldHRTF v1.0 (more complex)
		// x FreeFieldDirectivityTF v1.0 -> v1.1
		
		// if( IR )
		// {

		// }
		// else /* if( TF ) */
		// {

		// }
		
		return directivity;
	}
	else if( ext.compare( ".daff" ) )
	{
		auto directivity = std::make_unique<IHTA::Directivity::DirectivityInterfaceDAFF>( );

		// read data using ??

		return directivity;
	}
	else
	{
		return nullptr;
	}
}