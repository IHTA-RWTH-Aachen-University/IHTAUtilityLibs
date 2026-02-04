#include "directivity_DAFF.hpp"

std::unique_ptr<const IHTA::Directivity::ImpulseResponse> IHTA::Directivity::DirectivityInterfaceDAFF::get_impulse_response( const Direction& direction,
                                                                                                                             const size_t channel ) const
{
	throw std::runtime_error( "Not implemented yet." );
}

std::unique_ptr<const IHTA::Directivity::TransferFunction> IHTA::Directivity::DirectivityInterfaceDAFF::get_transfer_function( const Direction& direction,
                                                                                                                               const size_t channel ) const 
{
	throw std::runtime_error( "Not implemented yet." );
}

std::unique_ptr<const IHTA::Directivity::DirectivityInterface> IHTA::Directivity::load_directivity_daff( std::filesystem::path directivity_file )
{
	auto directivity = std::make_unique<IHTA::Directivity::DirectivityInterfaceDAFF>( );

	// read data using ??

	return nullptr; // TEMP
}