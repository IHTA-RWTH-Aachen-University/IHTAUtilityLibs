#include "IHTA/Directivity/directivity.hpp"

#include "directivity_DAFF.hpp"
#include "directivity_SOFA.hpp"

#include <numbers>

std::unique_ptr<IHTA::Directivity::DirectivityInterface> IHTA::Directivity::load_directivity( std::filesystem::path directivity_file )
{
	std::filesystem::path ext = directivity_file.extension( );

	if( ext.string( ) == ".sofa" )
	{
		return load_directivity_sofa( directivity_file );
	}
	else if( ext.compare( ".daff" ) )
	{
		return load_directivity_daff( directivity_file );
	}
	else
	{
		return nullptr;
	}
}
