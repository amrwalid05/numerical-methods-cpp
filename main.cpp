#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
using namespace std;

void line() {
    cout << "\n--------------------------------------------------\n";
}

// =========================================================
// (A) Newton Divided Difference Interpolation
// =========================================================
void newtonDividedDifference() {
    int n;

    cout << "\n[A] Newton Divided Difference Interpolation\n";
    cout << "Enter number of points: ";
    cin >> n;

    vector<double> x(n), y(n);
    vector<vector<double>> table(n, vector<double>(n, 0.0));

    cout << "Enter x and y values:\n";
    for (int i = 0; i < n; i++) {
        cout << "Point " << i + 1 << " (x y): ";
        cin >> x[i] >> y[i];
        table[i][0] = y[i];
    }

    // Construct divided difference table
    for (int j = 1; j < n; j++) {
        for (int i = 0; i < n - j; i++) {
            table[i][j] =
                (table[i + 1][j - 1] - table[i][j - 1]) /
                (x[i + j] - x[i]);
        }
    }

    cout << fixed << setprecision(6);
    cout << "\nDivided Difference Table:\n";

    cout << setw(12) << "x";
    for (int j = 0; j < n; j++) {
        cout << setw(15) << "Order " + to_string(j);
    }
    cout << "\n";

    for (int i = 0; i < n; i++) {
        cout << setw(12) << x[i];

        for (int j = 0; j < n - i; j++) {
            cout << setw(15) << table[i][j];
        }

        cout << "\n";
    }

    double value;
    cout << "\nEnter x value to interpolate: ";
    cin >> value;

    double result = table[0][0];
    double product = 1.0;

    cout << "\nIntermediate calculation:\n";
    cout << "Term 0 = " << table[0][0] << "\n";

    for (int i = 1; i < n; i++) {
        product *= (value - x[i - 1]);
        double term = table[0][i] * product;
        result += term;

        cout << "Term " << i << " = " << table[0][i]
             << " * product = " << term << "\n";
    }

    cout << "\nInterpolated value at x = "
         << value << " is: " << result << "\n";
}

// =========================================================
// Linear Regression
// Best fit line: y = bx + a
// =========================================================
void linearRegression() {
    int n;

    cout << "\n[B] Linear Regression\n";
    cout << "Enter number of points: ";
    cin >> n;

    vector<double> x(n), y(n);

    double sumX = 0;
    double sumY = 0;
    double sumXY = 0;
    double sumX2 = 0;

    cout << "Enter x and y values:\n";
    for (int i = 0; i < n; i++) {
        cout << "Point " << i + 1 << " (x y): ";
        cin >> x[i] >> y[i];

        sumX += x[i];
        sumY += y[i];
        sumXY += x[i] * y[i];
        sumX2 += x[i] * x[i];
    }

    double denominator = n * sumX2 - sumX * sumX;

    if (fabs(denominator) < 1e-12) {
        cout << "\nError: Cannot compute regression because denominator is zero.\n";
        return;
    }

    double b = (n * sumXY - sumX * sumY) / denominator;
    double a = (sumY - b * sumX) / n;

    cout << fixed << setprecision(6);

    cout << "\nSummations:\n";
    cout << "Sum X   = " << sumX << "\n";
    cout << "Sum Y   = " << sumY << "\n";
    cout << "Sum XY  = " << sumXY << "\n";
    cout << "Sum X^2 = " << sumX2 << "\n";

    cout << "\nBest fit straight line:\n";
    cout << "y = " << b << "x + " << a << "\n";
    cout << "a = " << a << "\n";
    cout << "b = " << b << "\n";

    double value;
    cout << "\nEnter x value to predict y: ";
    cin >> value;

    double predictedY = b * value + a;
    cout << "Predicted y = " << predictedY << "\n";
}

// =========================================================
// Function used in Numerical Integration
// =========================================================
double evaluateFunction(int choice, double x, const vector<double>& coeffs) {
    switch (choice) {
        case 1:
            return x * x;                  // f(x) = x^2

        case 2:
            return pow(x, 4);              // f(x) = x^4

        case 3:
            return sin(x);                 // f(x) = sin(x)

        case 4:
            return cos(x);                 // f(x) = cos(x)

        case 5:
            return exp(x);                 // f(x) = e^x

        case 6:
            return 1.0 / (1.0 + x * x);    // f(x) = 1/(1+x^2)

        case 7: {
            // Custom polynomial:
            // f(x) = c0 + c1*x + c2*x^2 + ...
            double result = 0.0;
            double power = 1.0;

            for (double c : coeffs) {
                result += c * power;
                power *= x;
            }

            return result;
        }

        default:
            return x * x;
    }
}

void chooseFunction(int& choice, vector<double>& coeffs) {
    cout << "\nChoose function f(x):\n";
    cout << "1) f(x) = x^2\n";
    cout << "2) f(x) = x^4\n";
    cout << "3) f(x) = sin(x)\n";
    cout << "4) f(x) = cos(x)\n";
    cout << "5) f(x) = e^x\n";
    cout << "6) f(x) = 1 / (1 + x^2)\n";
    cout << "7) Custom polynomial: c0 + c1*x + c2*x^2 + ...\n";
    cout << "Choice: ";
    cin >> choice;

    if (choice == 7) {
        int degree;

        cout << "Enter degree of polynomial: ";
        cin >> degree;

        coeffs.assign(degree + 1, 0.0);

        cout << "Enter coefficients from c0 to c" << degree << ":\n";
        for (int i = 0; i <= degree; i++) {
            cout << "c" << i << " = ";
            cin >> coeffs[i];
        }
    }
}

// =========================================================
// (C) Numerical Integration
// Normal and Composite Midpoint, Trapezoidal, Simpson's
// =========================================================
void numericalIntegration() {
    cout << "\n[C] Numerical Integration\n";

    int funcChoice;
    vector<double> coeffs;

    chooseFunction(funcChoice, coeffs);

    double a, b, h;

    cout << "\nEnter lower limit a: ";
    cin >> a;

    cout << "Enter upper limit b: ";
    cin >> b;

    cout << "Enter step size h for composite methods: ";
    cin >> h;

    if (h <= 0) {
        cout << "\nError: h must be positive.\n";
        return;
    }

    double exactN = (b - a) / h;
    int n = round(exactN);

    if (fabs(exactN - n) > 1e-6) {
        cout << "\nError: The step size h does not divide the interval equally.\n";
        cout << "Please choose h so that (b - a) / h is a whole number.\n";
        return;
    }

    auto f = [&](double x) {
        return evaluateFunction(funcChoice, x, coeffs);
    };

    cout << fixed << setprecision(6);

    // =====================================================
    // Normal / Simple Numerical Integration Methods
    // =====================================================

    double mid = (a + b) / 2.0;

    double simpleMidpoint = (b - a) * f(mid);

    double simpleTrapezoidal = (b - a) * ((f(a) + f(b)) / 2.0);

    double simpleSimpson =
        ((b - a) / 6.0) * (f(a) + 4 * f(mid) + f(b));

    cout << "\n========== Simple / Normal Methods ==========\n";

    cout << "\nMidpoint Method:\n";
    cout << "Midpoint = " << mid << "\n";
    cout << "f(Midpoint) = " << f(mid) << "\n";
    cout << "Result = " << simpleMidpoint << "\n";

    cout << "\nTrapezoidal Method:\n";
    cout << "f(a) = " << f(a) << "\n";
    cout << "f(b) = " << f(b) << "\n";
    cout << "Result = " << simpleTrapezoidal << "\n";

    cout << "\nSimpson's Method:\n";
    cout << "f(a) = " << f(a) << "\n";
    cout << "f(midpoint) = " << f(mid) << "\n";
    cout << "f(b) = " << f(b) << "\n";
    cout << "Result = " << simpleSimpson << "\n";

    // =====================================================
    // Composite Numerical Integration Methods
    // =====================================================

    cout << "\n========== Composite Methods ==========\n";
    cout << "\nCalculated number of subintervals n = " << n << "\n";
    cout << "Step size h = " << h << "\n";

    // Composite Midpoint Method
    double compositeMidpoint = 0.0;

    cout << "\nComposite Midpoint Table:\n";
    cout << setw(15) << "Midpoint"
         << setw(15) << "f(midpoint)" << "\n";

    for (int i = 0; i < n; i++) {
        double midpoint = a + (i + 0.5) * h;
        double fx = f(midpoint);

        compositeMidpoint += fx;

        cout << setw(15) << midpoint
             << setw(15) << fx << "\n";
    }

    compositeMidpoint *= h;

    // Composite Trapezoidal Method
    double compositeTrapezoidal = f(a) + f(b);

    cout << "\nComposite Trapezoidal Table:\n";
    cout << setw(15) << "x"
         << setw(15) << "f(x)" << "\n";

    for (int i = 0; i <= n; i++) {
        double xi = a + i * h;

        cout << setw(15) << xi
             << setw(15) << f(xi) << "\n";
    }

    for (int i = 1; i < n; i++) {
        double xi = a + i * h;
        compositeTrapezoidal += 2 * f(xi);
    }

    compositeTrapezoidal *= h / 2.0;

    // Composite Simpson's Method
    double compositeSimpson = 0.0;
    bool simpsonPossible = true;

    if (n % 2 != 0) {
        simpsonPossible = false;
    } else {
        compositeSimpson = f(a) + f(b);

        cout << "\nComposite Simpson's Table:\n";
        cout << setw(15) << "x"
             << setw(15) << "f(x)"
             << setw(15) << "Multiplier" << "\n";

        for (int i = 0; i <= n; i++) {
            double xi = a + i * h;
            int multiplier;

            if (i == 0 || i == n)
                multiplier = 1;
            else if (i % 2 == 0)
                multiplier = 2;
            else
                multiplier = 4;

            cout << setw(15) << xi
                 << setw(15) << f(xi)
                 << setw(15) << multiplier << "\n";
        }

        for (int i = 1; i < n; i++) {
            double xi = a + i * h;

            if (i % 2 == 0)
                compositeSimpson += 2 * f(xi);
            else
                compositeSimpson += 4 * f(xi);
        }

        compositeSimpson *= h / 3.0;
    }

    cout << "\nComposite Midpoint Method Result = "
         << compositeMidpoint << "\n";

    cout << "Composite Trapezoidal Method Result = "
         << compositeTrapezoidal << "\n";

    if (simpsonPossible) {
        cout << "Composite Simpson's Method Result = "
             << compositeSimpson << "\n";
    } else {
        cout << "Composite Simpson's Method cannot be applied because n is not even.\n";
    }
}

// =========================================================
// Print Difference Table
// =========================================================
void printDifferenceTable(
    const vector<double>& x,
    const vector<vector<double>>& diff,
    int n
) {
    cout << fixed << setprecision(6);

    cout << "\nForward Difference Table:\n";

    cout << setw(12) << "x";

    for (int j = 0; j < n; j++) {
        if (j == 0)
            cout << setw(15) << "y";
        else
            cout << setw(15) << "Delta^" + to_string(j) + "y";
    }

    cout << "\n";

    for (int i = 0; i < n; i++) {
        cout << setw(12) << x[i];

        for (int j = 0; j < n - i; j++) {
            cout << setw(15) << diff[i][j];
        }

        cout << "\n";
    }
}

// =========================================================
// (D) Numerical Differentiation
// Newton Forward and Backward Difference Formulas
// =========================================================
void numericalDifferentiation() {
    int n;

    cout << "\n[D] Numerical Differentiation\n";
    cout << "Enter number of equally spaced data points: ";
    cin >> n;

    if (n < 3) {
        cout << "\nError: At least 3 points are needed.\n";
        return;
    }

    vector<double> x(n), y(n);

    cout << "Enter x and y values:\n";
    for (int i = 0; i < n; i++) {
        cout << "Point " << i + 1 << " (x y): ";
        cin >> x[i] >> y[i];
    }

    double h = x[1] - x[0];

    // Check equal spacing
    for (int i = 1; i < n - 1; i++) {
        double currentH = x[i + 1] - x[i];

        if (fabs(currentH - h) > 1e-6) {
            cout << "\nError: x values are not equally spaced.\n";
            return;
        }
    }

    // Build forward difference table
    vector<vector<double>> diff(n, vector<double>(n, 0.0));

    for (int i = 0; i < n; i++) {
        diff[i][0] = y[i];
    }

    for (int j = 1; j < n; j++) {
        for (int i = 0; i < n - j; i++) {
            diff[i][j] = diff[i + 1][j - 1] - diff[i][j - 1];
        }
    }

    printDifferenceTable(x, diff, n);

    int method;

    cout << "\nChoose method:\n";
    cout << "1) Newton Forward Difference Derivatives near beginning\n";
    cout << "2) Newton Backward Difference Derivatives near ending\n";
    cout << "Choice: ";
    cin >> method;

    cout << fixed << setprecision(6);
    cout << "\nStep size h = " << h << "\n";

    if (method == 1) {
        // First derivative at x0:
        // f'(x0) = 1/h [Δy0 - 1/2 Δ²y0 + 1/3 Δ³y0 - 1/4 Δ⁴y0 + ...]
        double first = 0.0;

        for (int k = 1; k < n; k++) {
            double sign;

            if (k % 2 == 1)
                sign = 1.0;
            else
                sign = -1.0;

            first += sign * diff[0][k] / k;
        }

        first /= h;

        // Second derivative at x0:
        // f''(x0) = 1/h² [Δ²y0 - Δ³y0 + 11/12 Δ⁴y0 - 5/6 Δ⁵y0 + ...]
        double second = 0.0;

        if (n >= 3)
            second += diff[0][2];

        if (n >= 4)
            second -= diff[0][3];

        if (n >= 5)
            second += (11.0 / 12.0) * diff[0][4];

        if (n >= 6)
            second -= (5.0 / 6.0) * diff[0][5];

        second /= (h * h);

        cout << "\nUsing Newton Forward formulas at x = "
             << x[0] << "\n";

        cout << "First derivative f'(x)  = "
             << first << "\n";

        cout << "Second derivative f''(x) = "
             << second << "\n";
    }

    else if (method == 2) {
        // First derivative at xn:
        // f'(xn) = 1/h [∇yn + 1/2 ∇²yn + 1/3 ∇³yn + 1/4 ∇⁴yn + ...]
        double first = 0.0;

        for (int k = 1; k < n; k++) {
            first += diff[n - 1 - k][k] / k;
        }

        first /= h;

        // Second derivative at xn:
        // f''(xn) = 1/h² [∇²yn + ∇³yn + 11/12 ∇⁴yn + 5/6 ∇⁵yn + ...]
        double second = 0.0;

        if (n >= 3)
            second += diff[n - 3][2];

        if (n >= 4)
            second += diff[n - 4][3];

        if (n >= 5)
            second += (11.0 / 12.0) * diff[n - 5][4];

        if (n >= 6)
            second += (5.0 / 6.0) * diff[n - 6][5];

        second /= (h * h);

        cout << "\nUsing Newton Backward formulas at x = "
             << x[n - 1] << "\n";

        cout << "First derivative f'(x)  = "
             << first << "\n";

        cout << "Second derivative f''(x) = "
             << second << "\n";
    }

    else {
        cout << "\nInvalid choice.\n";
    }
}

// =========================================================
// Main Function
// =========================================================
int main() {
    cout << fixed << setprecision(6);

    int choice;

    do {
        line();

        cout << "Numerical Methods Project - C++\n";

        line();

        cout << "1) Newton Divided Difference Interpolation\n";
        cout << "2) Linear Regression\n";
        cout << "3) Numerical Integration\n";
        cout << "4) Numerical Differentiation\n";
        cout << "0) Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                newtonDividedDifference();
                break;

            case 2:
                linearRegression();
                break;

            case 3:
                numericalIntegration();
                break;

            case 4:
                numericalDifferentiation();
                break;

            case 0:
                cout << "\nProgram ended.\n";
                break;

            default:
                cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}