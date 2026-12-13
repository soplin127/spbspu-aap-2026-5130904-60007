#include "matrix.hpp"

#include <string>
#include <iostream>

namespace boikomikhail {
  BadMatrix::BadMatrix(std::string err):
    errmsg_(err) {};
  std::string BadMatrix::what()
  {
    return errmsg_;
  }

  TmpList::TmpList(Matrix &mtr):
    scounter_{0},
    str_{nullptr},
    matrix_(mtr) {};
  void TmpList::setScr(unsigned int &i)
  {
    scounter_ = i;
  };
  void TmpList::setStr(std::string *st)
  {
    str_ = st;
  };
  unsigned TmpList::getScr() const
  {
    return scounter_;
  };
  void TmpList::writeM(const int &strl)
  {
    if (matrix_.is_initilsd_) {
      if (!matrix_.column_number_ && !matrix_.row_number_) {
        return;
      }
      const unsigned i = (scounter_ / matrix_.getColumsCount());
      const unsigned j = (scounter_ % matrix_.getColumsCount());
      if (matrix_.is_dynamic_ && matrix_.is_initilsd_) {
        matrix_.mt_pointer_[i][j] = strl;
      } else if (!matrix_.is_dynamic_ && matrix_.is_initilsd_) {
        matrix_.st_pointer_[matrix_.column_number_ * i + j] = strl;
      }
    } else {
      throw BadMatrix("Failed to write in the matrix before initialization");
    }
  }

  Matrix::Matrix(const int &arrt):
    is_initilsd_{false},
    row_number_{0},
    column_number_{0},
    mt_pointer_{nullptr}
  {
    if (arrt < 1 || arrt > 2) {
      throw BadMatrix("Bad args");
    }
    arrt == Cfg::dynamic_idr ? is_dynamic_ = 1 : is_dynamic_ = 0;
  }
  void Matrix::arrInit()
  {
    if (!is_initilsd_) {
      if (!column_number_ || !row_number_) {
        mt_pointer_ = nullptr;
        is_initilsd_ = true;
        return;
      }
      if (is_dynamic_) {
        mt_pointer_ = new int *[row_number_];
        for (unsigned i{0}; i < row_number_; ++i) {
          mt_pointer_[i] = nullptr;
        }
        for (unsigned i{0}; i < row_number_; ++i) {
          mt_pointer_[i] = new int[column_number_]{0};
        }
        is_initilsd_ = true;
      } else if (!is_dynamic_ && getComps() < Cfg::smax_element) {
        for (int i{0}; i < Cfg::smax_element; ++i) {
          st_pointer_[i] = 0;
        }
        is_initilsd_ = true;
      }
    } else {
      throw BadMatrix("Failed to init matrix arr");
    };
  }
  unsigned Matrix::getColumsCount() const
  {
    return column_number_;
  }
  unsigned long long Matrix::getComps() const
  {
    return row_number_ * column_number_;
  }
  void Matrix::setRowNumber(const unsigned &rn)
  {
    row_number_ = rn;
  }
  void Matrix::setColumnNumber(const unsigned &cn)
  {
    column_number_ = cn;
  }
  unsigned Matrix::getMatrixLocalMin()
  {
    if (!is_initilsd_) {
      throw BadMatrix("Matrix is not initialized");
    }
    int localminv{0};
    if (row_number_ < 3 || column_number_ < 3) {
      return localminv;
    }
    if (is_dynamic_ && is_initilsd_) {
      for (unsigned i{1}; i < row_number_ - 1; ++i) {
        const int *__restrict const prev{mt_pointer_[i - 1]};
        const int *__restrict const cur{mt_pointer_[i]};
        const int *__restrict const next{mt_pointer_[i + 1]};

        int left{cur[0]};
        int center{cur[1]};
        for (unsigned j{1}; j + 1 < column_number_; ++j) {
          const int right{cur[j + 1]};
          if (left > center && right > center && prev[j] > center && next[j] > center) {
            ++localminv;
          }
          left = center;
          center = right;
        }
      }
    } else if (!is_dynamic_ && is_initilsd_) {
      for (unsigned i{1}; i < row_number_ - 1; ++i) {
        const int prev = column_number_ * (i - 1);
        const int cur = column_number_ * i;
        const int next = column_number_ * (i + 1);

        for (unsigned j{1}; j + 1 < column_number_; ++j) {
          const int left{st_pointer_[cur + j - 1]};
          const int center{st_pointer_[cur + j]};
          const int right{st_pointer_[cur + j + 1]};
          if (left > center && right > center && st_pointer_[prev + j] > center && st_pointer_[next + j] > center) {
            ++localminv;
          }
        }
      }
    }
    return localminv;
  }
  Matrix::~Matrix()
  {
    if (is_dynamic_ && mt_pointer_ != nullptr && is_initilsd_) {
      for (unsigned i{0}; i < row_number_; ++i) {
        if (mt_pointer_[i] != nullptr) {
          delete[] mt_pointer_[i];
        }
      }
    }
    if (mt_pointer_ != nullptr) {
      delete[] mt_pointer_;
    }
  }

}
