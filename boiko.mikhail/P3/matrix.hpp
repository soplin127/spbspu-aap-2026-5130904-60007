#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <stdexcept>
#include <string>

namespace boikomikhail {
  struct Cfg {
    static constexpr unsigned char dynamic_idr{2};
    static constexpr unsigned char in_file_argc{2};
    static constexpr unsigned char exp_arg_count{3};
    static constexpr unsigned short smax_element{10000};
  };

  class BadMatrix: public std::exception {
  private:
    std::string errmsg_;

  public:
    BadMatrix(std::string err);
    std::string what();
  };
  class TmpList;
  class Matrix {
    friend class TmpList;

  private:
    bool is_dynamic_;
    bool is_initilsd_;
    unsigned row_number_;
    unsigned column_number_;
    int st_pointer_[Cfg::smax_element];
    int **mt_pointer_;

  public:
    Matrix(const int &arrt);
    void arrInit();
    unsigned getColumsCount() const;
    unsigned long long getComps() const;
    void setRowNumber(const unsigned &cn);
    void setColumnNumber(const unsigned &cn);

    unsigned getMatrixLocalMin();

    ~Matrix();
  };
  class TmpList {
    friend std::ifstream &operator>>(std::ifstream &ifs, TmpList &tmpl);

  private:
    unsigned scounter_;
    const std::string *str_;
    Matrix &matrix_;

  public:
    TmpList(Matrix &mtr);
    void setScr(unsigned int &i);
    unsigned getScr() const;
    void setStr(std::string *st);
    void writeM(const int &strl);
  };
}
#endif
