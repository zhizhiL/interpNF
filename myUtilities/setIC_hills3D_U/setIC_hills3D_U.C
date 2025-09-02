#include "argList.H"
#include "fvMesh.H"
#include "volFields.H"
#include "IOobject.H"
#include <cmath>

using namespace Foam;

int main(int argc, char *argv[])
{
    #include "setRootCase.H"
    #include "createTime.H"
    #include "createMesh.H"

    // Constants
    double a = 0.04;  // Example value, adjust as needed, meter
    double C = 25;  // Example value, adjust as needed, m^-1 s^-1
    double inletVelocityValue = 0;  // Inlet velocity magnitude

    volVectorField U
    (
        IOobject
        (
            "U",
            // runTime.timeName(),
            Time::timeName(runTime.time().value(), 6),
            mesh,
            IOobject::MUST_READ,
            IOobject::AUTO_WRITE
        ),
        mesh
        // dimensionedVector("U", dimensionSet(0,1,-1,0,0,0,0), vector::zero)  // Initializing U to zero
    );

    forAll(U, cellI)
    {
        const point& cellCentre = mesh.C()[cellI];
        double x = cellCentre.x();
        double y = cellCentre.y();
        double z = cellCentre.z();
        double r_squared = x*x + y*y + z*z;

        vector velField(0, 0, 0);  // Initialize to zero for each cell

        // Set inlet velocity for a specific boundary, e.g., left boundary (assuming x = 0 is the inlet)
        if (x == 0) {  // Check if this cell is on the left boundary
            velField.x() = inletVelocityValue;  // Set x-component of velocity
            velField.y() = 0;  // Set y-component of velocity
            velField.z() = 0;  // Set z-component of velocity
        } else if (r_squared <= a*a) {
            velField.x() = -(C/5) * (2*(y*y + z*z) + x*x - a*a);
            velField.y() = (C/5) * x*y;
            velField.z() = (C/5) * x*z;
        } else {
            double r_powers = std::pow(static_cast<double>(r_squared), 2.5);  // Correcting power calculation
            velField.x() = -(C*a*a*a*a*a/15) * (((y*y + z*z) - 2*x*x) / r_powers + 2/(a*a*a));
            velField.y() = (C*a*a*a*a*a/5) * (x*y / r_powers);
            velField.z() = (C*a*a*a*a*a/5) * (x*z / r_powers);
        }

        U[cellI] = velField;
    }
    // Update boundary conditions
    // U.correctBoundaryConditions();

    U.write();

    Info << "Initial U field set based on specified conditions" << Foam::endl;

    return 0;
}
