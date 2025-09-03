#include "IHTA/Directivity/directivity.hpp"

namespace IHTA::Directivity
{
	class IHTADIRECTIVITY_EXPORT DirectivityInterfaceDAFF : public DirectivityInterface
	{
	public:
		std::optional<ImpulseResponse> get_impulse_response( const Direction& direction ) { return std::nullopt; }
		std::optional<TransferFunction> get_transfer_function( const Direction& direction ) { return std::nullopt; }
	};

} // namespace IHTA::Directivity
