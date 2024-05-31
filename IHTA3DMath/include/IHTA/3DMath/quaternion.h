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

#include <IHTA_3d_math_export.h>
#include <optional>

namespace IHTA::N3DMath
{
	class Vector;

	///
	/// \brief View-Up representation of a Quaternion rotation.
	///
	struct ViewUp
	{
		Vector view;
		Vector up;
		std::optional<Vector> right;
	}

	///
	/// \brief Euler angle representation of a Quaternion rotation.
	///
	/// Uses z-y-x intrinsic rotations.
	///
	struct EulerAngles
	{
		double yaw;
		double pitch;
		double roll;
	}

	///
	/// \brief IHTA Quaternion class.
	///
	/// \todo detail description
	///
	class IHTA3DMATH_EXPORT Quaternion
	{
	public:
		///
		/// \brief Construct a new Quaternion object
		///
		/// \param x x component of the Quaternion.
		/// \param y y component of the Quaternion.
		/// \param z z component of the Quaternion.
		/// \param w w component of the Quaternion.
		///
		Quaternion( double x, double y, double z, double w );

		///
		/// \brief Helper enum for selecting the component of the Quaternion.
		///
		enum class Component
		{
			X,
			Y,
			Z,
			W
		};

		///
		/// \brief Access a component of the Quaternion.
		/// \param component the component to access.
		/// \return the a reference to the component value.
		///
		double& operator[]( Component component );

		///
		/// \copydoc operator[](Component)
		/// \p const overload.
		///
		const double& operator[]( Component component ) const;

		///
		/// \brief Methods to convert to view-up-format.
		/// \todo Depending on how the reset of the interface looks like, this might change.
		/// \{
		ViewUp get_view_up( ) const;
		EulerAngles get_euler_angles( ) const;
		/// \}

		///
		/// \brief Set the Quaternion from other rotation representations.
		///
		/// \{
		void set_from( const ViewUp& );
		void set_from( const EulerAngles& );
		/// \}
	};

	///
	/// \brief Rotate the given Vector with the given Quaternion.
	/// \param vector the Vector to rotate.
	/// \param quat the rotation to apply.
	/// \return the rotated Vector.
	///
	Vector rotate_vector( const Vector& vector, const Quaternion& quat );




    Quaternion operator+( const Quaternion& q ) const;
    void operator+=( const Quaternion& q );
    Quaternion operator-( const Quaternion& q ) const;
    void operator-=( const Quaternion& q );
    Quaternion operator*( const Quaternion& q ) const;
    void operator*=( const Quaternion& q );
    Quaternion operator/( const Quaternion& q ) const;
    void operator/=( const Quaternion& q );
	inline bool operator==( const Quaternion& other ) const;
    inline bool operator!=( const Quaternion& other ) const;
	
    // Return a quaternion representing an identity rotation
    Quaternion Identity( );

    // Normalize the quaternion 
    Quaternion normalized( ) const;

    // Return the quaternion describing the inverse rotation 
    Quaternion inverse( ) const;

    // Return the conjugated quaternion
    Quaternion conjugate( ) const;

    // Return true if this is approximately equal to other, within the precision
    bool isApprox( const Quaternion& other, const prec) const;


} // namespace IHTA::N3DMath

#endif