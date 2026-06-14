package main

import (
	"fmt"
	"math"
)

type Matrix struct {
	n int
	A [][]float64
	b []float64
	L [][]float64
	U [][]float64
}

func NewMatrix(size int) *Matrix {
	m := &Matrix{
		n: size,
		A: make([][]float64, size),
		b: make([]float64, size),
		L: make([][]float64, size),
		U: make([][]float64, size),
	}

	for i := 0; i < size; i++ {
		m.A[i] = make([]float64, size)
		m.L[i] = make([]float64, size)
		m.U[i] = make([]float64, size)
	}

	return m
}

func (m *Matrix) SetCoefficient(i, j int, value float64) {
	m.A[i][j] = value
}

func (m *Matrix) SetRHS(i int, value float64) {
	m.b[i] = value
}

func (m *Matrix) PrintSystem() {
	fmt.Println("\nСИСТЕМА ЛИНЕЙНЫХ УРАВНЕНИЙ:")
	for i := 0; i < m.n; i++ {
		for j := 0; j < m.n; j++ {
			if m.A[i][j] >= 0 && j > 0 {
				fmt.Printf("+")
			}
			fmt.Printf("%.2fx%d ", m.A[i][j], j+1)
		}
		fmt.Printf("= %.2f\n", m.b[i])
	}
	fmt.Println()
}

func (m *Matrix) PrintSolution(x []float64) {
	fmt.Println("\nРЕШЕНИЕ СИСТЕМЫ:")
	for i := 0; i < m.n; i++ {
		fmt.Printf("x%d = %.6f\n", i+1, x[i])
	}
	fmt.Println()
}

func (m *Matrix) LUDecompose() bool {
	for i := 0; i < m.n; i++ {
		for j := 0; j < m.n; j++ {
			if i == j {
				m.L[i][j] = 1.0
			} else {
				m.L[i][j] = 0.0
			}
			m.U[i][j] = 0.0
		}
	}

	for i := 0; i < m.n; i++ {
		for j := i; j < m.n; j++ {
			sum := 0.0
			for k := 0; k < i; k++ {
				sum += m.L[i][k] * m.U[k][j]
			}
			m.U[i][j] = m.A[i][j] - sum
		}

		if math.Abs(m.U[i][i]) < 1e-12 {
			fmt.Printf("Ошибка: нулевой диагональный элемент U[%d][%d]\n", i, i)
			return false
		}

		for j := i + 1; j < m.n; j++ {
			sum := 0.0
			for k := 0; k < i; k++ {
				sum += m.L[j][k] * m.U[k][i]
			}
			m.L[j][i] = (m.A[j][i] - sum) / m.U[i][i]
		}
	}

	return true
}

func (m *Matrix) SolveForward() []float64 {
	y := make([]float64, m.n)

	for i := 0; i < m.n; i++ {
		sum := 0.0
		for j := 0; j < i; j++ {
			sum += m.L[i][j] * y[j]
		}
		y[i] = m.b[i] - sum
	}

	return y
}

func (m *Matrix) SolveBackward(y []float64) []float64 {
	x := make([]float64, m.n)

	for i := m.n - 1; i >= 0; i-- {
		sum := 0.0
		for j := i + 1; j < m.n; j++ {
			sum += m.U[i][j] * x[j]
		}
		x[i] = (y[i] - sum) / m.U[i][i]
	}

	return x
}

func (m *Matrix) Solve() []float64 {
	fmt.Println("LU-РАЗЛОЖЕНИЕ:")

	if !m.LUDecompose() {
		fmt.Println("LU-разложение невозможно!")
		return nil
	}

	fmt.Println("\nМатрица L:")
	for i := 0; i < m.n; i++ {
		for j := 0; j < m.n; j++ {
			fmt.Printf("%.4f\t", m.L[i][j])
		}
		fmt.Println()
	}

	fmt.Println("\nМатрица U:")
	for i := 0; i < m.n; i++ {
		for j := 0; j < m.n; j++ {
			fmt.Printf("%.4f\t", m.U[i][j])
		}
		fmt.Println()
	}

	y := m.SolveForward()
	fmt.Println("\nВектор y (Ly = b):")
	for i := 0; i < m.n; i++ {
		fmt.Printf("y%d = %.6f\n", i+1, y[i])
	}

	x := m.SolveBackward(y)
	return x
}

func (m *Matrix) CalculateDeterminant() float64 {
	det := 1.0
	for i := 0; i < m.n; i++ {
		det *= m.U[i][i]
	}
	return det
}