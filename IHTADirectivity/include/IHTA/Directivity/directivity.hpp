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

#include <IHTA_directivity_export.h>
#include <complex>
#include <filesystem>
#include <optional>
#include <valarray>

namespace IHTA::Directivity
{
	// @Q: Direction angles in degrees or radians & where is pi?
	struct IHTADIRECTIVITY_EXPORT Direction
	{
		float azimuth, elevation; // radians
	};

	struct IHTADIRECTIVITY_EXPORT ImpulseResponse
	{
		size_t size;
		std::valarray<float> value, time; // need to have same length
		Direction direction;

		// ...
	};

	struct IHTADIRECTIVITY_EXPORT TransferFunction
	{
		size_t size;
		std::valarray<std::complex<float>> value;
		std::valarray<float> frequency;
		Direction direction;

		// ...
	};

	class IHTADIRECTIVITY_EXPORT DirectivityInterface
	{
	public:
		virtual std::optional<ImpulseResponse> get_impulse_response( const Direction& direction )   = 0;
		virtual std::optional<TransferFunction> get_transfer_function( const Direction& direction ) = 0;
	};

	IHTADIRECTIVITY_EXPORT std::unique_ptr<DirectivityInterface> load_directivity( std::filesystem::path directivity_file );
} // namespace IHTA::Directivity

#endif