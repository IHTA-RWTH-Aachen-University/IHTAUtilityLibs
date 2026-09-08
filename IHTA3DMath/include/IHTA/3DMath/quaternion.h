/**
 * \file quaternion.h
 * \brief Header for the Quaternion class.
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

#ifndef INCLUDE_WATCHER_IHTA_QUATERNION
#define INCLUDE_WATCHER_IHTA_QUATERNION

#include <cmath>
#include <cstddef>
#include <ostream>
#include <stdexcept>

#include <glm/glm.hpp>
#include <glm/gtc/constants.hpp>
#include <glm/gtc/quaternion.hpp>

#include <IHTA_3d_math_export.h>

#include "vector.h"

namespace IHTA::N3DMath
{
	class IHTA3DMATH_EXPORT IhtaAxisAndAngle
	{
	public:
		IhtaAxisAndAngle( ) : axis( 0.0f, 0.0f, 1.0f ), angle( 0.0f ) {}
		IhtaAxisAndAngle( const IhtaVector3D& vAxis, float fAngle ) : axis( vAxis ), angle( fAngle )
		{
			if( axis.GetLength( ) > 0.0f )
				axis.Normalize( );
		}

		IhtaVector3D axis;
		float angle;
	};

	class IHTA3DMATH_EXPORT IhtaQuaternion
	{
	public:
		IhtaQuaternion( ) : m_Data( 1.0f, 0.0f, 0.0f, 0.0f ) {}
		IhtaQuaternion( float w, float x, float y, float z ) : m_Data( w, x, y, z ) {}
		explicit IhtaQuaternion( const glm::quat& q ) : m_Data( q ) {}
		IhtaQuaternion( const IhtaAxisAndAngle& aa ) : m_Data( glm::angleAxis( aa.angle, aa.axis.GetGLMVector( ) ) ) {}
		IhtaQuaternion( const IhtaVector3D& from, const IhtaVector3D& to )
		{
			const auto f = glm::normalize( from.GetGLMVector( ) );
			const auto t = glm::normalize( to.GetGLMVector( ) );
			const auto dot = glm::dot( f, t );

			if( dot >= 0.9999f )
			{
				m_Data = glm::quat( 1.0f, 0.0f, 0.0f, 0.0f );
				return;
			}

			if( dot <= -0.9999f )
			{
				glm::vec3 axis = glm::cross( glm::vec3( 1.0f, 0.0f, 0.0f ), f );
				if( glm::length( axis ) < 0.001f )
					axis = glm::cross( glm::vec3( 0.0f, 1.0f, 0.0f ), f );
				m_Data = glm::angleAxis( glm::pi<float>( ), glm::normalize( axis ) );
				return;
			}

			const auto axis = glm::normalize( glm::cross( f, t ) );
			m_Data = glm::angleAxis( std::acos( glm::clamp( dot, -1.0f, 1.0f ) ), axis );
		}

		float& operator[]( std::size_t i )
		{
			switch( i )
			{
			case 0: return m_Data.w;
			case 1: return m_Data.x;
			case 2: return m_Data.y;
			case 3: return m_Data.z;
			default: throw std::out_of_range( "IhtaQuaternion index out of range" );
			}
		}

		const float& operator[]( std::size_t i ) const
		{
			switch( i )
			{
			case 0: return m_Data.w;
			case 1: return m_Data.x;
			case 2: return m_Data.y;
			case 3: return m_Data.z;
			default: throw std::out_of_range( "IhtaQuaternion index out of range" );
			}
		}

		void Normalize( ) { m_Data = glm::normalize( m_Data ); }
		IhtaQuaternion Normalized( ) const { return IhtaQuaternion( glm::normalize( m_Data ) ); }
		IhtaAxisAndAngle GetAxisAndAngle( ) const
		{
			const auto ang = glm::angle( m_Data );
			const auto ax = glm::axis( m_Data );
			return IhtaAxisAndAngle( IhtaVector3D( ax.x, ax.y, ax.z ), ang );
		}
		IhtaQuaternion operator*( const IhtaQuaternion& other ) const { return IhtaQuaternion( m_Data * other.m_Data ); }
		IhtaQuaternion& operator*=( const IhtaQuaternion& other )
		{
			m_Data *= other.m_Data;
			return *this;
		}
		IhtaVector3D operator*( const IhtaVector3D& v ) const
		{
			const auto rotated = m_Data * v.GetGLMVector( );
			return IhtaVector3D( rotated.x, rotated.y, rotated.z );
		}
		glm::quat& GetGLMQuat( ) { return m_Data; }
		const glm::quat& GetGLMQuat( ) const { return m_Data; }
		operator glm::quat( ) const { return m_Data; }
		bool operator==( const IhtaQuaternion& other ) const { return glm::all( glm::epsilonEqual( m_Data, other.m_Data, 1.0e-5f ) ); }
		bool operator!=( const IhtaQuaternion& other ) const { return !( *this == other ); }

	private:
		glm::quat m_Data;
	};

	using AxisAndAngle = IhtaAxisAndAngle;
	using Quaternion = IhtaQuaternion;
	using Vector = IhtaVector3D;
	using VistaAxisAndAngle = IhtaAxisAndAngle;
	using VistaQuaternion = IhtaQuaternion;
	using VistaVector3D = IhtaVector3D;

} // namespace IHTA::N3DMath

using IhtaAxisAndAngle = IHTA::N3DMath::IhtaAxisAndAngle;
using IhtaQuaternion = IHTA::N3DMath::IhtaQuaternion;
using VistaAxisAndAngle = IHTA::N3DMath::IhtaAxisAndAngle;
using VistaQuaternion = IHTA::N3DMath::IhtaQuaternion;

#endif