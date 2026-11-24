/**
 * \file polygon.h
 * \brief Header for the polygon class.
 * \author Pascal Palenda ppa@akustik.rwth-aachen.de
 * \copyright
 * Copyright 2021-2023 Institute for Hearing Technology and Acoustics (IHTA) RWTH Aachen University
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

#ifndef INCLUDE_WATCHER_IHTA_POLYGON
#define INCLUDE_WATCHER_IHTA_POLYGON

#include <IHTA/3DMath/vector.h>
#include <vector>

namespace IHTA::N3DMath
{
	struct IhtaPolygon
	{
		void GetPolyPoints( std::vector<IHTA::N3DMath::IhtaVector*>& vv3PolyPoints ) const
		{
			vv3PolyPoints.clear( );
			vv3PolyPoints.reserve( m_polyPoints.size( ) );
			for( auto& point: m_polyPoints )
			{
				vv3PolyPoints.push_back( &point );
			}
		}

		IHTA::N3DMath::IhtaVector GetUpVector( ) const { return m_upVector; }

		void SetPolyPoints( const std::vector<IHTA::N3DMath::IhtaVector*>& vv3PolyPoints )
		{
			m_polyPoints.clear( );
			m_polyPoints.reserve( vv3PolyPoints.size( ) );
			for( const auto* point: vv3PolyPoints )
				if( point != nullptr )
					m_polyPoints.push_back( *point );

			m_upVector = IHTA::N3DMath::IhtaVector( 0.0f, 0.0f, 1.0f );
			if( m_polyPoints.size( ) >= 3 )
			{
				const auto normal = ( m_polyPoints[1] - m_polyPoints[0] ).Cross( m_polyPoints[2] - m_polyPoints[0] );
				if( !normal.GetIsZeroVector( ) )
					m_upVector = normal.GetNormalized( );
			}
		}

	private:
		mutable std::vector<IHTA::N3DMath::IhtaVector> m_polyPoints;
		IHTA::N3DMath::IhtaVector m_upVector { 0.0f, 0.0f, 1.0f };
	};


} // namespace IHTA::N3DMath

#endif
