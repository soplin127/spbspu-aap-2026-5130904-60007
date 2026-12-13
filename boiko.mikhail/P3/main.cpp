#include "matrix.hpp"

#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>

namespace boikomikhail {
  std::ifstream &operator>>(std::ifstream &ifs, TmpList &tmpl)
  {
    const int strl{std::stoi(*tmpl.str_)};
    switch (tmpl.scounter_) {
    case 0:
      strl < 0 ? throw BadMatrix("Invalid columns number given") : tmpl.matrix_.setRowNumber(strl);
      break;
    case 1:
      strl < 0 ? throw BadMatrix("Invalid rows number given") : tmpl.matrix_.setColumnNumber(strl);
      tmpl.matrix_.arrInit();
      break;
    default:
      tmpl.scounter_ -= 2;
      if (!tmpl.matrix_.getComps()) {
        break;
      }
      if (tmpl.scounter_ < tmpl.matrix_.getComps()) {
        tmpl.writeM(strl);
      } else {
        throw BadMatrix("Given matrix has too many elements");
      }
      break;
    }
    return ifs;
  }
}

int main(int argc, char *argv[])
{
  try {
    if (argc - 1 != boikomikhail::Cfg::exp_arg_count) {
      throw std::invalid_argument("Not enough, or too many arguments(expected 3)");
    };
    if (std::stoi(argv[1]) < 1 || std::stoi(argv[1]) > 2) {
      throw std::invalid_argument("First arg is out of range");
    };
    std::string *st{nullptr};
    try {
      st = new std::string;
      std::ifstream m_in(argv[boikomikhail::Cfg::in_file_argc]);
      std::ofstream m_out(argv[boikomikhail::Cfg::in_file_argc + 1]);

      if (!m_in.is_open() || !m_out.is_open()) {
        delete st;
        throw std::runtime_error("Failed to open IN/OUT stream for given file(s)");
      }
      boikomikhail::Matrix matrix{std::stoi(argv[1])};
      boikomikhail::TmpList mlist{matrix};
      unsigned int i{0};
      for (; m_in >> *st; ++i) {
        mlist.setScr(i);
        mlist.setStr(st);
        m_in >> mlist;
      }
      if (i < 2 || i - 2 < matrix.getComps()) {
        m_in.close();
        m_out.close();
        throw boikomikhail::BadMatrix("Emtpy file or not enough elements");
      }
      m_out << matrix.getMatrixLocalMin();
      delete st;
      m_in.close();
      m_out.close();
    } catch (boikomikhail::BadMatrix &e) {
      delete st;
      std::cerr << e.what() << std::endl;
      return 2;
    }

  } catch (const std::exception &e) {
    std::cerr << e.what() << std::endl;
    return 1;
  }
  return 0;
}
