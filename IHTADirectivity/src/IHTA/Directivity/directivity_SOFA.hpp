#include "IHTA/Directivity/directivity.hpp"

namespace IHTA::Directivity
{
	class IHTADIRECTIVITY_EXPORT DirectivityInterfaceSOFA : public DirectivityInterface
	{
	public:
		std::unique_ptr<ImpulseResponse> get_impulse_response( const Direction& direction, const Ear ear = LEFT );
		std::unique_ptr<TransferFunction> get_transfer_function( const Direction& direction, const Ear ear = LEFT );

		// public but considered private, only parent class DirectivityInterface will be handled

		size_t m_M; // = number of measurements
		size_t m_E; // = number of emitters
		size_t m_R; // = number of receivers
		size_t m_N; // = number of samples or frequencies

		Domain m_Domain;                         // = TIME OR FREQUENCY,
		ChannelComposition m_ChannelComposition; // = MONAURAL or BINAURAL (1 or 2)
		DirectivityOrientation m_Orientation;    // = OUTWARD or INWARD

		// Absolute receiver position
		std::vector<Direction> m_ReceiverDirection; // ^= ListenerPosition + ReceiverPosition
		// Absolute emitter position @Q: Should be 1 at (0,0,0)?
		std::vector<Direction> m_EmitterDirection; // ^= SourcePosition + EmitterPosition

		// Frequency Bins
		double m_SamplingRate;               // = Data_SamplingRate if IR
		std::vector<double> m_FrequencyBins; // = N if TF
		// std::vector<double> m_FrequencyBins; // = N if TF
		// Directivity Data
		std::vector<double> m_DataIR;               // = Data_IR if IR @Q: How to separate L and R?
		std::vector<std::complex<double>> m_DataTF; // = Data_Real + i * Data_Imag if TF

	private:
		// Wrapper methods for getting data from flat vector
		size_t get_flat_index( const size_t measurement, const size_t receiver, const size_t sample );
		size_t minimize_angular_distance(Direction target, std::vector<Direction>& candidates);
	};

} // namespace IHTA::Directivity
