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

#include <IHTA_3d_math_export.h>

namespace IHTA::N3DMath
{
	///
	/// \brief IHTA Vector class.
	///
	/// \todo detail description
	///
	class IHTA3DMATH_EXPORT Vector
	{	
	public:
	// Constructor
	Vector( double x = 0.0, double y = 0.0, double z = 0.0 ) 
		: x( x ), y( y ), z( z ) { };

	// Get components X, Y, Z of the vector
	double getX( ) const
	{
		return x;
	}
	double getY() const
	{ return y;
	}
	double getZ() const
	{ return z;
	}
	// Get values
	void getValues( float values[3] ) const
	{
		values[0] = x;
		values[1] = y;
		values[2] = z;
	}

	// Set components X, Y, Z of the vector
	void setX( double x ) 
	{ 
		this->x = x; 
	}
	void setY( double y )
	{
		this->y = y; 
	}
	void setZ( double z ) 
	{ 
		this->z = z; 
	}
	// Set values
	void setValues( const float values[3] )
	{
		x = values[0];
		y = values[1];
		z = values[2];
	}
	
	double& operator[]( const int i ) 
	{
		return vector[i];
	}
	const double& operator[]( const int i ) const
	{
		return vector[i];
	}



	// Length of the vector
	double length( ) const 
	{ 
		return std::sqrt( x * x + y * y + z * z ); 
	}

	// Dot product of the vectors
	double dot( const Vector& other ) const 
	{ 
		return x * other.x + y * other.y + z * other.z; 
	}

	// Cross product of the vectors
	Vector cross( const Vector& other ) const 
	{ 
		return Vector( y * other.z - z * other.y, z * other.x - x * other.z, x * other.y - y * other.x ); 
	}

	// Normalize the vector
	Vector normalize( ) const
	{
		double Length = length( );
		return Vector( x / Length, y / Length, z / Length );
	}

	// Vector addition
	Vector operator+( const Vector& other ) const 
	{ 
		return Vector( x + other.x, y + other.y, z + other.z ); 
	}
	// Addition of two vectors
	friend void operator+=( Vector& vector1, const Vector& vector2 )
	{
		vector1.x += vector2.x;
		vector1.y += vector2.y;
		vector1.z += vector2.z;
	}
	
	// Vector subtraction
	Vector operator-( const Vector& other ) const 
	{ 
		return Vector( x - other.x, y - other.y, z - other.z ); 
	}
	// Subtraction of two vectors
	friend void operator-=( Vector& vector1, const Vector& vector2 )
	{
		vector1.x -= vector2.x;
		vector1.y -= vector2.y;
		vector1.z -= vector2.z;
	}

	// Vector multiplication by scalar
	Vector operator*( double scalar ) const 
	{ 
		return Vector( x * scalar, y * scalar, z * scalar ); 
	}
	// Vector multiplication by another vector
	Vector operator*( const Vector& other ) const 
	{ 
		return Vector( x * other.x, y * other.y, z * other.z ); 
	}
	// Multiplication of two vectors
	friend void operator*=( Vector& vector1, const Vector& vector2 )
	{
		vector1.x *= vector2.x;
		vector1.y *= vector2.y;
		vector1.z *= vector2.z;
	}

	// Vector division by scalar
	Vector operator/( double scalar ) const
	{
		if( scalar != 0.0 )
			return Vector( x / scalar, y / scalar, z / scalar );
		else
			throw std::invalid_argument( "Division by zero." );
	}
	// Vector division by another vector
	Vector operator/( const Vector& other ) const
	{
		if( other.x != 0.0 && other.y != 0.0 && other.z != 0.0 )
			return Vector( x / other.x, y / other.y, z / other.z );
		else
			throw std::invalid_argument( "Division by zero." );
	}
	// Devision of two vectors
	friend void operator/=( Vector& vector1, const Vector& vector2 )
	{
		if( vector2.x != 0.0 && vector2.y != 0.0 && vector2.z != 0.0 )
		{
			vector1.x /= vector2.x;
			vector1.y /= vector2.y;
			vector1.z /= vector2.z;
		}
		else 
			throw std::invalid_argument( "Division by zero." );
	}

	// Check if two vectors are equal
	bool operator==( const Vector& other ) const 
	{ 
		return x == other.x && y == other.y && z == other.z; 
	}
	// Check if two vectors are not equal
	bool operator!=( const Vector& other ) const 
	{ 
		return !( *this == other ); 
	}

	private:
	   double vector[3],x,y,z;
} // namespace IHTA::N3DMath

#endif
