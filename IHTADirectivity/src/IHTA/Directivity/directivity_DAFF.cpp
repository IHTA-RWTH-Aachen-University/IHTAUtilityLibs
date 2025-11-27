#include "directivity_DAFF.hpp"

#include <DAFF.h>

std::unique_ptr<IHTA::Directivity::ImpulseResponse> IHTA::Directivity::DirectivityInterfaceDAFF::get_impulse_response( const Direction& direction, const size_t channel )
{
	throw std::runtime_error( "Not implemented yet." );
}

std::unique_ptr<IHTA::Directivity::TransferFunction> IHTA::Directivity::DirectivityInterfaceDAFF::get_transfer_function( const Direction& direction,
                                                                                                                         const size_t channel )
{
	throw std::runtime_error( "Not implemented yet." );
}

std::unique_ptr<IHTA::Directivity::DirectivityInterface> IHTA::Directivity::load_directivity_daff( std::filesystem::path directivity_file )
{
	auto directivity = std::make_unique<IHTA::Directivity::DirectivityInterfaceDAFF>( );

	auto daff_file = DAFFReader::create( );
	daff_file->openFile( directivity_file.string( ) );

	auto type = (DAFF_CONTENT_TYPES)daff_file->getContentType( );
	// auto content = daff_file->getContent();

	switch( type )
	{
		case DAFF_IMPULSE_RESPONSE:
			//
			throw std::runtime_error( "Not implemented yet: content type " + std::to_string( type ) );
			break;
		case DAFF_MAGNITUDE_SPECTRUM:
			//
			throw std::runtime_error( "Not implemented yet: content type " + std::to_string( type ) );
			break;
		case DAFF_PHASE_SPECTRUM:
			//
			throw std::runtime_error( "Not implemented yet: content type " + std::to_string( type ) );
			break;
		case DAFF_MAGNITUDE_PHASE_SPECTRUM:
			//
			throw std::runtime_error( "Not implemented yet: content type " + std::to_string( type ) );
			break;
		case DAFF_DFT_SPECTRUM:
			//
			throw std::runtime_error( "Not implemented yet: content type " + std::to_string( type ) );
			break;
		default:
			throw std::runtime_error( "Unsupported content type: " + std::to_string( type ) );
	}

	// read data using ??

	return nullptr; // TEMP
}