package main

import (
	"fmt"
	"math"
)

func main() {
	fmt.Println("\nРЕШЕНИЕ СЛАУ МЕТОДОМ LU-РАЗЛОЖЕНИЯ")
	fmt.Println("ε = 10^-3\n")

	system := NewMatrix(4)

	A := [4][4]float64{
		{1.25, -0.04, 0.21, -1.16},
		{0.25, -1.23, -1.14, -0.09},
		{-0.21, -1.14, 0.8, -0.13},
		{0.15, -1.31, 0.06, -1.09},
	}

	b := [4]float64{-1.24, -1.09, 2.56, 1.25}

	for i := 0; i < 4; i++ {
		for j := 0; j < 4; j++ {
			system.SetCoefficient(i, j, A[i][j])
		}
		system.SetRHS(i, b[i])
	}

	system.PrintSystem()

	x := system.Solve()

	if x != nil {
		system.PrintSolution(x)

		det := system.CalculateDeterminant()
		fmt.Printf("Определитель: %.6f\n", det)

		fmt.Println("\nПРОВЕРКА:")
		for i := 0; i < 4; i++ {
			sum := 0.0
			for j := 0; j < 4; j++ {
				sum += A[i][j] * x[j]
			}
			fmt.Printf("Уравнение %d: %.6f = %.2f (разница: %.6f)\n",
				i+1, sum, b[i], math.Abs(sum-b[i]))
		}
	}
}