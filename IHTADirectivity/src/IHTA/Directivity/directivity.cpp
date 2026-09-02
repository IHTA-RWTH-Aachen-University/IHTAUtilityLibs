#include "IHTA/Directivity/directivity.hpp"

#include "directivity_DAFF.hpp"
#include "directivity_SOFA.hpp"

#include <numbers>

std::unique_ptr<const IHTA::Directivity::DirectivityInterface> IHTA::Directivity::load_directivity( std::filesystem::path directivity_file )
{
	std::filesystem::path ext = directivity_file.extension( );

	try
	{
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
	catch( const std::exception& e )
	{
		throw std::runtime_error( "Error while loading the directivity '" + directivity_file.filename( ).string( ) + "': " + std::string( e.what( ) ) );
	}
}
