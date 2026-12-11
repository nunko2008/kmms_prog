#include <iostream>
#include <cmath>

double calculate_ln(const double x, const double epsilon);

int main() {
	double epsilon;
	double x1, x2;
	double dx;
	std::cout << "Введите значения x1, x2, точность (epsilon) и шаг (dx): ";
	std::cin >> x1 >> x2 >> epsilon >> dx;

	if (x1 < 0) {
	    x1 = 0;
	}
	if (x2 > 2) {
	    x2 = 2;
	}
	int steps = (x2 - x1) / dx;

	for (int cur_x = 0; cur_x <= steps + 1; cur_x++) {
	    int cur_point = x1 + cur_x * dx;
		std::cout << "F(" << cur_point << ") = " << calculate_ln(cur_point, epsilon) << std::endl;
    }
}

double calculate_ln(const double x, const double epsilon) {
	int steps = 0;
	int sign = 1;
	double fx_result = 0;
    double bracket_power = std::pow(x - 1, steps + 1);
    double product =
        bracket_power *
        (x * (steps + 1) - 2 * steps - 3) /
        (steps * steps + 3 * steps + 1);

	while (std::abs(product) > epsilon) {
	    // E (-1) ** steps * [ (x - x0) ** steps + 1 / steps + 1]
		fx_result += sign * bracket_power / (steps + 1);
		sign *= -1;
		steps++;
	}

	return fx_result;
}
