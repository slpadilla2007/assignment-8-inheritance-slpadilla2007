#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

//Made so I don't have to rewrite this over and over
double randNum() {

	return rand() % 101;

}

class Field {
  private:
    double *F;
	public:
		//Default constructor
		Field() {
			F = (double*) malloc(sizeof(double)*3);
			//Makes each value 0.1 by default
			for (int i = 0; i < 3; i++) {
				F[i] = 0;
			}
		}
		//Overload constructors
		Field(double x) {
			F = (double*) malloc(sizeof(double)*3);
			F[0] = x;
			F[1] = 0;
			F[2] = 0;
		}

		Field(double x, double y) {
			F = (double*) malloc(sizeof(double)*3);
			F[0] = x;
			F[1] = y;
			F[2] = 0;
		}

		Field(double x, double y, double z) {
			F = (double*) malloc(sizeof(double)*3);
			F[0] = x;
			F[1] = y;
			F[2] = z;
		}
		//Default destructor
		~Field() {
			free(F);
		}
		//All setter funcs
		void setX(double x) {
			F[0] = x;
		}
		void setY(double y) {
			F[1] = y;
		}
		void setZ(double z) {
			F[2] = z;
		}
		void setXYZ(double x, double y, double z) {
			F[0] = x;
			F[1] = y;
			F[2] = z;
		}
		//All getter funcs
		double getX() {
			return F[0];
		}
		double getY() {
			return F[1];
		}
		double getZ() {
			return F[2];
		}
		//Magnitude func
		double calcMagnitude() {
			double magnitude;
			//magnitude = sqrt(x^2 + y^2 + z^2)
			magnitude = sqrt((F[0]*F[0])+(F[1]*F[1])+(F[2]*F[2]));
			return magnitude;
		}

};

class Electric_Field : public Field {

	private:
		double elecCalc;
	public:
		//Default constructor
		Electric_Field() : Field() {
			elecCalc = 0;
		}
		//Overload constructors
		Electric_Field(double x) : Field(x) {
			elecCalc = 0;
		}

		Electric_Field(double x, double y) : Field(x, y) {
			elecCalc = 0;
		}

		Electric_Field(double x, double y, double z) : Field(x, y, z) {
			elecCalc = 0;
		}

		//Initializing base class to retrieve new values
		Electric_Field(Electric_Field &other) : Field(other.getX(), other.getY(), other.getZ()) {
		}

		//Overload operator with +
		Electric_Field operator+(Electric_Field &other) {
			double x = this->getX() + other.getX();
			double y = this->getY() + other.getY();
			double z = this->getZ() + other.getZ();
			return Electric_Field (x, y, z);
		}

		double innerProduct() {
			return ((getX()*getX())+(getY()*getY())+(getZ()*getZ()));
		}

};

class Magnetic_Field : public Field {
	
	private:
		double magCalc;
	public:
		//Default constructor
		Magnetic_Field() : Field() {
			magCalc = 0;
		}
		//Overload constructors
		Magnetic_Field(double x) : Field(x) {
			magCalc = 0;
		}

		Magnetic_Field(double x, double y) : Field(x, y) {
			magCalc = 0;
		}

		Magnetic_Field(double x, double y, double z) : Field(x, y, z) {
			magCalc = 0;
		}
		//Initializing base class to retrieve new values
		Magnetic_Field(Magnetic_Field &other) : Field(other.getX(), other.getY(), other.getZ()) {
		}
		//Overload operator with +
		Magnetic_Field operator+(Magnetic_Field &other) {
			double x = this->getX() + other.getX();
			double y = this->getY() + other.getY();
			double z = this->getZ() + other.getZ();
			return Magnetic_Field (x, y, z);
		}
		//Unit vector funcs
		double unitX() {
			//x divided by magnitude
			return (getX()/calcMagnitude());
		}
		double unitY() {
			//y divided by magnitude
			return (getY()/calcMagnitude());
		}
		double unitZ() {
			//z divided by magnitude
			return (getZ()/calcMagnitude());
		}

};

int main() {
	
	srand(time(0));

	//Makes all needed electric and magnetic fields
	Electric_Field E_default;
	Electric_Field E_components(randNum(), randNum(), randNum());
	Magnetic_Field M_default;
	Magnetic_Field M_components(randNum(), randNum(), randNum());
	
	//Prints default electric field
	cout << "~~~~~~~~~~" << endl;
	cout << "Default electric field:" << endl;
	cout << "x: " << E_default.getX() << endl
		<< "y: " << E_default.getY() << endl
		<< "z: " << E_default.getZ() << endl;
	
	//Sets default electric field to new values, then prints again
	E_default.setX(randNum());
	E_default.setY(randNum());
	E_default.setZ(randNum());
	cout << "~~~~~~~~~~" << endl;
	cout << "Default electric field post-set:" << endl;
	cout << "x: " << E_default.getX() << endl
		<< "y: " << E_default.getY() << endl
		<< "z: " << E_default.getZ() << endl;
	
	//Prints preset electic field
	cout << "~~~~~~~~~~" << endl;
	cout << "Preset electric field:" << endl;
	cout << "x: " << E_components.getX() << endl
		<< "y: " << E_components.getY() << endl
		<< "z: " << E_components.getZ() << endl;
	
	//Prints preset electric field magnitude
	cout << "~~~~~~~~~~" << endl;
	cout << "Preset electric field magnitude:" << endl;
	cout << E_components.calcMagnitude() << endl;
	
	//Prints preset electric field inner product
	cout << "~~~~~~~~~~" << endl;
	cout << "Preset electric field inner product:" << endl;
	cout << E_components.innerProduct() << endl;

	//Makes and prints an electric field made using the overload operator
	Electric_Field E_added = E_default + E_components;
	cout << "~~~~~~~~~~" << endl;
	cout << "Overload operator electric field:" << endl;
	cout << "x: " << E_added.getX() << endl
		<< "y: " << E_added.getY() << endl
		<< "z: " << E_added.getZ() << endl;
	
	//Prints default magnetic field
	cout << "~~~~~~~~~~" << endl;
	cout << "Default magnetic field:" << endl;
	cout << "x: " << M_default.getX() << endl
		<< "y: " << M_default.getY() << endl
		<< "z: " << M_default.getZ() << endl;
	
	//Sets default magnetic field to new values, then prints again
	M_default.setXYZ(randNum(), randNum(), randNum());
	cout << "~~~~~~~~~~" << endl;
	cout << "Default magnetic field post-set:" << endl;
	cout << "x: " << M_default.getX() << endl
		<< "y: " << M_default.getY() << endl
		<< "z: " << M_default.getZ() << endl;
	
	//Prints preset magnetic field
	cout << "~~~~~~~~~~" << endl;
	cout << "Preset magnetic field:" << endl;
	cout << "x: " << M_components.getX() << endl
		<< "y: " << M_components.getY() << endl
		<< "z: " << M_components.getZ() << endl;
	
	//Prints preset magnetic field magnitude
	cout << "~~~~~~~~~~" << endl;
	cout << "Preset magnetic field magnitude:" << endl;
	cout << M_components.calcMagnitude() << endl;

	//Prints preset magnetic field's unit vectors
	cout << "~~~~~~~~~~" << endl;
	cout << "Preset magnetic field unit vector:" << endl;
	cout << "x unit vector: " << M_components.unitX() << endl
		<< "y unit vector: " << M_components.unitY() << endl
		<< "z unit vector: " << M_components.unitZ() << endl;

	//Makes and prints an electric field made using the overload operator
	Magnetic_Field M_added = M_default + M_components;
	cout << "~~~~~~~~~~" << endl;
	cout << "Overload operator magnetic field:" << endl;
	cout << "x: " << M_added.getX() << endl
		<< "y: " << M_added.getY() << endl
		<< "z: " << M_added.getZ() << endl;
	
	//Code done waaaw yay yippee wahoo
	return 0;

}
