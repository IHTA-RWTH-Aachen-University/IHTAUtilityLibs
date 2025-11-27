/**
 * \file directivity.hpp
 * \brief Main header file for the IHTA Directivity library.
 * \author Pascal Palenda ppa@akustik.rwth-aachen.de
 * \author Matthias Tillmann
 * \copyright
 * Copyright 2023-2024 Institute for Hearing Technology and Acoustics (IHTA) RWTH Aachen University
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 */

#ifndef INCLUDE_WATCHER_IHTA_DIRECTIVITY
#define INCLUDE_WATCHER_IHTA_DIRECTIVITY

#include "KDTreeVectorOfVectorsAdaptor.h"

#include <IHTA_directivity_export.h>
#include <complex>
#include <filesystem>
#include <optional>
#include <valarray>

namespace IHTA::Directivity
{
	typedef KDTreeVectorOfVectorsAdaptor<std::vector<std::vector<double>>, double> KDTreePositions;

	struct IHTADIRECTIVITY_EXPORT Direction
	{
		float azimuth, elevation; // radians
	};

	enum struct Domain
	{
		TIME      = 0,
		FREQUENCY = 1
	};

	enum struct Orientation
	{
		OUTWARD,
		INWARD
	};

	enum struct DimensionDefiner
	{
		NONE,
		EMITTER,
		RECEIVER,
		DATA_REAL,
		DATA_IR
	};

	struct SOFAConvention
	{
		std::string name;
		std::vector<std::string> valid_versions;
		Domain domain;
		Orientation orientation;
		std::vector<std::reference_wrapper<size_t>> dimensionality_data;
		std::vector<std::vector<std::reference_wrapper<size_t>>> dimensionality_source, dimensionality_emitter, dimensionality_listener, dimensionality_receiver;
		DimensionDefiner definition_E, definition_R, definition_M, definition_N;
	};

	struct IHTADIRECTIVITY_EXPORT ImpulseResponse
	{
		size_t size;
		std::valarray<double> value, time; // need to have same length
		Direction direction;

		// ...
	};

	struct IHTADIRECTIVITY_EXPORT TransferFunction
	{
		size_t size;
		std::valarray<std::complex<double>> value;
		std::valarray<double> frequency;
		Direction direction;

		// ...
	};

	class IHTADIRECTIVITY_EXPORT DirectivityInterface
	{
	public:
		/// @brief Retrieve the impulse response of a specific direction.
		/// @param direction The direction in azimuth and elevation angle in radians.
		/// @param channel (Optional) The requested channel; e.g. left or right ear (0 or 1).
		/// @return Pointer to a struct containing all samples of the inpule response and corresponding time stamps. Null pointer if the dataset does not contain an
		/// impulse response or if the given direction is invalid.
		virtual std::unique_ptr<ImpulseResponse> get_impulse_response( const Direction& direction, const size_t channel = 0 ) = 0;

		/// @brief Retrieve the transfer function of a specific direction.
		/// @param direction The direction in azimuth and elevation angle in radians.
		/// @param channel (Optional) The requested channel; e.g. left or right ear (0 or 1).
		/// @return Pointer to a struct containing all coefficients of the transfer function and corresponding frequency bins. Null pointer if the dataset does not
		/// contain a transfer function or if the given direction is invalid.
		virtual std::unique_ptr<TransferFunction> get_transfer_function( const Direction& direction, const size_t channel = 0 ) = 0;

		// Metadata
		std::string m_FileName, m_SofaConvention;
		size_t m_NumEmitters, m_NumReceivers;

		Domain m_Domain;           // = TIME OR FREQUENCY,
		Orientation m_Orientation; // = OUTWARD or INWARD
		size_t m_NumChannels; // (m_Orientation == OUTWARD): = m_M or (m_Orientation == INWARD): = m_R
	};
	/// @brief Loads the contents of a directivity file. Currently supported are .sofa (.daff tbd).
	/// @param directivity_file Path to the directivity file.
	/// @return Unique pointer to the directivity interface.
	IHTADIRECTIVITY_EXPORT std::unique_ptr<DirectivityInterface> load_directivity( std::filesystem::path directivity_file );
	Direction convert_position_to_direction( double x, double y, double z );
	std::vector<double> convert_direction_to_position( double azimuth, double elevation );
	std::vector<double> normalize( double x, double y, double z );
} // namespace IHTA::Directivity

#endif