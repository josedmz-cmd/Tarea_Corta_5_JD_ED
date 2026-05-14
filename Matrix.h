#pragma once

#include <stdexcept>
#include <iostream>
#include <ctime>

using std::runtime_error;
using std::cout;
using std::endl;

template <typename E>
class Matrix {
private:
	E** matrix;
	int rows;
	int cols;

public:
	Matrix(int rows, int cols) {
		if (rows < 1 || cols < 1)
			throw runtime_error("Invalid size.");
		matrix = new E * [rows];
		for (int i = 0; i < rows; i++)
			matrix[i] = new E[cols];
		this->rows = rows;
		this->cols = cols;
	}

	~Matrix() {
		for (int i = 0; i < rows; i++)
			delete[] matrix[i];
		delete[] matrix;
	}

	void setValue(int r, int c, E value) {
		if (r < 0 || r >= rows)
			throw runtime_error("Invalid row.");
		if (c < 0 || c >= cols)
			throw runtime_error("Invalid column.");
		matrix[r][c] = value;
	}

	void setAll(E value) {
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				matrix[i][j] = value;
	}

	E getValue(int r, int c) {
		if (r < 0 || r >= rows)
			throw runtime_error("Invalid row.");
		if (c < 0 || c >= cols)
			throw runtime_error("Invalid column.");
		return matrix[r][c];
	}

	int getRows() {
		return rows;
	}

	int getCols() {
		return cols;
	}

	void print() {
		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < cols; j++)
				cout << matrix[i][j] << "\t";
			cout << endl;
		}
	}

	void transpose() {
		E** newMatrix = new E * [cols];
		for (int i = 0; i < cols; i++)
			newMatrix[i] = new E[rows];
		for (int i = 0; i < rows; i++)
			for (int j = 0; j < cols; j++)
				newMatrix[j][i] = matrix[i][j];
		for (int i = 0; i < rows; i++)
			delete[] matrix[i];
		delete[] matrix;
		matrix = newMatrix;
		int temp = rows;
		rows = cols;
		cols = temp;
	}

	void addRow(E value) {
		E** newMatrix = new E * [rows + 1];
		for (int i = 0; i < rows; i++)
			newMatrix[i] = matrix[i];
		newMatrix[rows] = new E[cols];
		for (int j = 0; j < cols; j++)
			newMatrix[rows][j] = value;
		delete[] matrix;
		matrix = newMatrix;
		rows++;
	}

	void addColumn(E value) {
		E** newMatrix = new E * [rows];
		for (int i = 0; i < rows; i++) {
			newMatrix[i] = new E[cols + 1];
			for (int j = 0; j < cols; j++) {
				newMatrix[i][j] = matrix[i][j];
			}
			newMatrix[i][cols] = value;
			delete[] matrix[i];
		}
		delete[] matrix;
		matrix = newMatrix;
		cols++;
	}

	void removeRow(int row) {
		if (row < 0 || row >= rows)
			throw runtime_error("Invalid row to remove.");
		delete[] matrix[row];
		E** newMatrix = new E * [rows - 1];
		int newIndex = 0;
		for (int i = 0; i < rows; i++) {
			if (i != row) {
				newMatrix[newIndex] = matrix[i];
				newIndex++;
			}
		}
		delete[] matrix;
		matrix = newMatrix;
		rows--;
	}

	void removeColumn(int col) {
		if (col < 0 || col >= cols)
			throw runtime_error("Invalid column to remove.");
		E** newMatrix = new E * [rows];
		for (int i = 0; i < rows; i++) {
			newMatrix[i] = new E[cols - 1];
			int newCol = 0;
			for (int j = 0; j < cols; j++) {
				if (j != col) {
					newMatrix[i][newCol] = matrix[i][j];
					newCol++;
				}
			}
			delete[] matrix[i];
		}
		delete[] matrix;
		matrix = newMatrix;
		cols--;
	}
};

