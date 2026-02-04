#include "IHTA/Directivity/directivity.hpp"

namespace IHTA::Directivity
{
	class DirectivityInterfaceDAFF : public DirectivityInterface
	{
	public:
		std::unique_ptr<const ImpulseResponse> get_impulse_response( const Direction& direction, const size_t channel ) const override;
		std::unique_ptr<const TransferFunction> get_transfer_function( const Direction& direction, const size_t channel ) const override;
	};

	std::unique_ptr<const DirectivityInterface> load_directivity_daff( std::filesystem::path directivity_file );

} // namespace IHTA::Directivity
