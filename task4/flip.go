package main

import (
	"fmt"
	"math"
)

type FlipGame struct {
	n, m  int
	board [][]int
}

func NewFlipGame(rows, cols int, initial [][]int) *FlipGame {
	// Создаём копию доски
	board := make([][]int, rows)
	for i := 0; i < rows; i++ {
		board[i] = make([]int, cols)
		copy(board[i], initial[i])
	}
	return &FlipGame{
		n:     rows,
		m:     cols,
		board: board,
	}
}

func (fg *FlipGame) countDifferences(target [][]int) int {
	diff := 0
	for i := 0; i < fg.n; i++ {
		for j := 0; j < fg.m; j++ {
			if fg.board[i][j] != target[i][j] {
				diff++
			}
		}
	}
	return diff
}

func (fg *FlipGame) countMoves(target [][]int) int {
	// Создаём копию доски для симуляции
	temp := make([][]int, fg.n)
	for i := 0; i < fg.n; i++ {
		temp[i] = make([]int, fg.m)
		copy(temp[i], fg.board[i])
	}
	moves := 0

	// Жадный алгоритм: идём слева направо, сверху вниз
	for i := 0; i < fg.n; i++ {
		for j := 0; j < fg.m; j++ {
			if temp[i][j] != target[i][j] {
				// Нужно перевернуть
				moves++
				temp[i][j] ^= 1 // переворачиваем текущую

				// Переворачиваем соседа (правого или нижнего)
				if j+1 < fg.m {
					temp[i][j+1] ^= 1
				} else if i+1 < fg.n {
					temp[i+1][j] ^= 1
				} else {
					// Если нет соседей - невозможно
					return math.MaxInt32
				}
			}
		}
	}

	// Проверяем, совпадает ли с целевым паттерном
	for i := 0; i < fg.n; i++ {
		for j := 0; j < fg.m; j++ {
			if temp[i][j] != target[i][j] {
				return math.MaxInt32
			}
		}
	}

	return moves
}

func (fg *FlipGame) Solve() int {
	// Генерируем два шахматных паттерна
	pattern1 := make([][]int, fg.n)
	pattern2 := make([][]int, fg.n)
	
	for i := 0; i < fg.n; i++ {
		pattern1[i] = make([]int, fg.m)
		pattern2[i] = make([]int, fg.m)
		for j := 0; j < fg.m; j++ {
			if (i+j)%2 == 0 {
				pattern1[i][j] = 0
				pattern2[i][j] = 1
			} else {
				pattern1[i][j] = 1
				pattern2[i][j] = 0
			}
		}
	}

	fmt.Println("\nПаттерн 1 (0 на чётных):")
	fg.printBoard(pattern1)
	fmt.Println("Паттерн 2 (1 на чётных):")
	fg.printBoard(pattern2)

	// Считаем минимальное количество ходов
	moves1 := fg.countMoves(pattern1)
	moves2 := fg.countMoves(pattern2)

	fmt.Printf("\nХодов для паттерна 1: ")
	if moves1 == math.MaxInt32 {
		fmt.Print("-1")
	} else {
		fmt.Print(moves1)
	}
	
	fmt.Printf("\nХодов для паттерна 2: ")
	if moves2 == math.MaxInt32 {
		fmt.Print("-1")
	} else {
		fmt.Print(moves2)
	}
	fmt.Println()

	result := moves1
	if moves2 < result {
		result = moves2
	}

	if result == math.MaxInt32 {
		fmt.Println("\nНевозможно достичь ни одного паттерна!")
		return -1
	}

	fmt.Printf("\nМинимальное количество ходов: %d\n", result)
	return result
}

func (fg *FlipGame) printBoard(b [][]int) {
	for i := 0; i < fg.n; i++ {
		for j := 0; j < fg.m; j++ {
			fmt.Printf("%d ", b[i][j])
		}
		fmt.Println()
	}
	fmt.Println()
}

func main() {
	fmt.Println("МИНИМАЛЬНЫЕ ХОДЫ ДЛЯ ПАТТЕРНА")
	
	var n, m int
	fmt.Print("\nВведите размеры доски N x M: ")
	fmt.Scan(&n, &m)
	
	board := make([][]int, n)
	for i := 0; i < n; i++ {
		board[i] = make([]int, m)
	}
	
	fmt.Println("Введите доску (0 - орёл, 1 - решка):")
	for i := 0; i < n; i++ {
		for j := 0; j < m; j++ {
			fmt.Scan(&board[i][j])
		}
	}
	
	fmt.Println("\nИсходная доска:")
	for i := 0; i < n; i++ {
		for j := 0; j < m; j++ {
			fmt.Printf("%d ", board[i][j])
		}
		fmt.Println()
	}
	
	game := NewFlipGame(n, m, board)
	game.Solve()
}