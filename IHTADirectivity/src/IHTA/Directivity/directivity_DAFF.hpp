#include "IHTA/Directivity/directivity.hpp"

namespace IHTA::Directivity
{
	class IHTADIRECTIVITY_EXPORT DirectivityInterfaceDAFF : public DirectivityInterface
	{
	public:
		std::unique_ptr<ImpulseResponse> get_impulse_response( const Direction& direction, const size_t channel ) { throw std::exception { "Not implemented yet." }; }
		std::unique_ptr<TransferFunction> get_transfer_function( const Direction& direction, const size_t channel ) { throw std::exception { "Not implemented yet." }; }
	};

} // namespace IHTA::Directivity
