#include "IHTA/Directivity/directivity.hpp"

namespace IHTA::Directivity
{
	class IHTADIRECTIVITY_EXPORT DirectivityInterfaceSOFA : public DirectivityInterface
	{
	public:
		std::optional<ImpulseResponse> get_impulse_response( const Direction& direction );
		std::optional<TransferFunction> get_transfer_function( const Direction& direction );

	private:
		// @Q: Only one "relevant" direction array?
		// Absolute receiver position
		std::vector<Direction> m_ReceiverDirection; // ^= ListenerPosition + ReceiverPosition
		// Absolute emitter position @Q: Should be 1 at (0,0,0)?
		std::vector<Direction> m_EmitterDirection; // ^= SourcePosition + EmitterPosition

		// Frequency Bins
		double m_SamplingRate;              // = Data_SamplingRate if IR
		std::vector<double> m_FrequencyBin; // = N if TF
		// Directivity Data
		std::vector<std::vector<std::vector<double>>> m_DataIR;               // = Data_IR if IR @Q: How to separate L and R?
		std::vector<std::vector<std::vector<std::complex<double>>>> m_DataTF; // = Data_Real + i * Data_Imag if TF
	};

} // namespace IHTA::Directivity
