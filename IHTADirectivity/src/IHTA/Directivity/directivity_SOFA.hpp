#include "IHTA/Directivity/directivity.hpp"

namespace IHTA::Directivity
{
	class IHTADIRECTIVITY_EXPORT DirectivityInterfaceSOFA : public DirectivityInterface
	{
	public:
		std::unique_ptr<ImpulseResponse> get_impulse_response( const Direction& direction, const size_t channel = 0 );
		std::unique_ptr<TransferFunction> get_transfer_function( const Direction& direction, const size_t channel = 0 );

		// public but considered private, only parent class DirectivityInterface will be handled

		size_t m_M; // = number of measurements
		size_t m_E; // = number of emitters
		size_t m_R; // = number of receivers
		size_t m_N; // = number of samples or frequencies

		// Absolute receiver position
		std::shared_ptr<KDTreePositions> m_ReceiverPosition; // ^= ListenerPosition + ReceiverPosition
		// Absolute emitter position
		std::shared_ptr<KDTreePositions> m_EmitterPosition; // ^= SourcePosition + EmitterPosition

		// Frequency Bins
		double m_SamplingRate;               // = Data_SamplingRate if IR
		std::vector<double> m_FrequencyBins; // = N if TF

		// Directivity Data
		std::vector<double> m_DataIR;               // = Data_IR if IR
		std::vector<std::complex<double>> m_DataTF; // = Data_Real + i * Data_Imag if TF

	private:
		void find_closest_direction( size_t& ret_index, std::vector<double>& matched_position, Direction direction );
		size_t get_flat_index( const size_t measurement, const size_t receiver, const size_t sample = 0 );
	};

	std::unique_ptr<DirectivityInterface> load_directivity_sofa( std::filesystem::path directivity_file );

} // namespace IHTA::Directivity
