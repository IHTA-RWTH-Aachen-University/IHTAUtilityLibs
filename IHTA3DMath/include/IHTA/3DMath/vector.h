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
	double getX( ) const;
	double getY() const;
	double getZ() const;
	// Get values
    void getValues( float values[3] ) const;

	// Set components X, Y, Z of the vector
	void setX( double x ) ;
	void setY( double y );
	void setZ( double z ) ;
	// Set values
    void setValues( double x, double y, double z );

	// brief Access a component of the vector.
    // param component the component to access.
    // return the a reference to the component value.
	double& operator[]( const int i ) ;
	// copydoc operator[](Component)
	// p const overload.
	const double& operator[]( const int i ) const;



	// Length of the vector
	double length( ) const ;

	// Dot product of the vectors
	double dot( const Vector& other ) const ;

	// Cross product of the vectors
	Vector cross( const Vector& other ) const ;

   // Clamp a vector to a minimum and maximum
   // clamp each of the coordinates individually first; 
    void clamp( const Vector& vector, const Vector& v3Min, const Vector& v3Max );
    double ComponentWiseClamp( double value, double min, double max ) const;
 

	// Normalize the vector
	Vector normalize( ) const;

	// Homogenise the vector
    Vector homogenise( ) const;

    // Compute absolute value of a vector
    Vector getAbsolute( ) const;


	// Vector addition
	Vector operator+( const Vector& other ) const ;
	// Addition of two vectors
	friend void operator+=( Vector& vector1, const Vector& vector2 );
	
	// Vector subtraction
	Vector operator-( const Vector& other ) const ;
	// Subtraction of two vectors
	friend void operator-=( Vector& vector1, const Vector& vector2 );

	// Vector multiplication by scalar
	Vector operator*( double scalar ) const ;
	// Vector multiplication by another vector
	Vector operator*( const Vector& other ) const ;
	// Multiplication of two vectors
	friend void operator*=( Vector& vector1, const Vector& vector2 );

	// Vector division by scalar
	Vector operator/( double scalar ) const;
	// Vector division by another vector
	Vector operator/( const Vector& other ) const;
	// Devision of two vectors
	friend void operator/=( Vector& vector1, const Vector& vector2 );

	// Check if two vectors are equal
	bool operator==( const Vector& other ) const ;
	// Check if two vectors are not equal
	bool operator!=( const Vector& other ) const ;


	// swap with another vector
	void swap( Vector& other );

	//degree to rad
    float DegToRad( const float fDegrees );

    //rad to degree
    float RadToDeg( const float fRadians );

    //get center of the sphere
    double getCenter( Vector );

    // Get the radius of the sphere.
    float GetRadius( ) const;
	
    // Get the volume of the bounding sphere.
    float GetVolume( ) const;

	//Checks whether the Vector is valid, i.e. whether or not it contains NaNs or INFs
    bool CheckForValidity( ) const;



	// Rotate the current vector around the given axis by the given angle
    // param axis vector taken as fixed axes
    // param angle angle to rotate
    // Return the rotated vector
    Vector rotate( const Vector& axis, double angle ) const;


    // Calculate the distance between the current vector and another vector
    double distanceTo( const Vector& other ) const;

    // Return string representation of the current vector for debugging and output.
    std::string toString( ) const;
/* {
	std::ostringstream oss;
	oss << "Vector(" << x << ", " << y << ", " << z << ")";
	return oss.str( );
}*/


    // Check if the current vector is perpendicular to another vector
    bool isOrthogonal( const Vector& other ) const;


    // Initialise a vector from an array
    static Vector fromArray( const double arr[3] );


    // Project the current vector onto another vector
    Vector projectOnto( const Vector& other ) const;

    // Translates the current vector by the specified offset
    Vector translate( const Vector& offset ) const;


	private:
	   double vector[3],x,y,z;
} // namespace IHTA::N3DMath

#endif
