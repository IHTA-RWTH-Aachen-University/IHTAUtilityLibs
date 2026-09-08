/**
 * \file vector.h
 * \brief Header for the 3D vector class.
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

#ifndef INCLUDE_WATCHER_IHTA_VECTOR
#define INCLUDE_WATCHER_IHTA_VECTOR

#include <cmath>
#include <cstddef>
#include <ostream>
#include <stdexcept>

#include <glm/glm.hpp>
#include <glm/gtc/epsilon.hpp>
#include <glm/gtx/norm.hpp>

#include <IHTA_3d_math_export.h>

namespace IHTA::N3DMath
{
	class IHTA3DMATH_EXPORT IhtaVector3D
	{
	public:
		using value_type = float;

		IhtaVector3D( ) : m_Data( 0.0f ) {}
		IhtaVector3D( float x, float y, float z ) : m_Data( x, y, z ) {}
		explicit IhtaVector3D( const glm::vec3& v ) : m_Data( v ) {}

		float& operator[]( std::size_t i )
		{
			switch( i )
			{
			case 0: return m_Data.x;
			case 1: return m_Data.y;
			case 2: return m_Data.z;
			default: throw std::out_of_range( "IhtaVector3D index out of range" );
			}
		}

		const float& operator[]( std::size_t i ) const
		{
			switch( i )
			{
			case 0: return m_Data.x;
			case 1: return m_Data.y;
			case 2: return m_Data.z;
			default: throw std::out_of_range( "IhtaVector3D index out of range" );
			}
		}

		void SetValues( float x, float y, float z ) { m_Data = glm::vec3( x, y, z ); }
		float GetLength( ) const { return glm::length( m_Data ); }
		void Normalize( )
		{
			const auto len = glm::length( m_Data );
			if( len > 0.0f )
				m_Data /= len;
		}
		IhtaVector3D Normalized( ) const
		{
			const auto len = glm::length( m_Data );
			return len > 0.0f ? IhtaVector3D( m_Data / len ) : IhtaVector3D( 0.0f, 0.0f, 0.0f );
		}
		float Dot( const IhtaVector3D& other ) const { return glm::dot( m_Data, other.m_Data ); }
		IhtaVector3D Cross( const IhtaVector3D& other ) const { return IhtaVector3D( glm::cross( m_Data, other.m_Data ) ); }
		IhtaVector3D operator+( const IhtaVector3D& other ) const { return IhtaVector3D( m_Data + other.m_Data ); }
		IhtaVector3D operator-( const IhtaVector3D& other ) const { return IhtaVector3D( m_Data - other.m_Data ); }
		IhtaVector3D operator*( float scalar ) const { return IhtaVector3D( m_Data * scalar ); }
		friend IhtaVector3D operator*( float scalar, const IhtaVector3D& v ) { return v * scalar; }
		IhtaVector3D operator/( float scalar ) const { return IhtaVector3D( m_Data / scalar ); }
		IhtaVector3D& operator+=( const IhtaVector3D& other )
		{
			m_Data += other.m_Data;
			return *this;
		}
		IhtaVector3D& operator-=( const IhtaVector3D& other )
		{
			m_Data -= other.m_Data;
			return *this;
		}
		bool operator==( const IhtaVector3D& other ) const { return glm::all( glm::epsilonEqual( m_Data, other.m_Data, 1.0e-5f ) ); }
		bool operator!=( const IhtaVector3D& other ) const { return !( *this == other ); }
		glm::vec3& GetGLMVector( ) { return m_Data; }
		const glm::vec3& GetGLMVector( ) const { return m_Data; }
		operator glm::vec3( ) const { return m_Data; }
		friend std::ostream& operator<<( std::ostream& os, const IhtaVector3D& v )
		{
			os << "(" << v[0] << ", " << v[1] << ", " << v[2] << ")";
			return os;
		}

	private:
		glm::vec3 m_Data;
	};

	using Vector = IhtaVector3D;
	using VistaVector3D = IhtaVector3D;

} // namespace IHTA::N3DMath

using IhtaVector3D = IHTA::N3DMath::IhtaVector3D;
using VistaVector3D = IHTA::N3DMath::IhtaVector3D;

#endif
