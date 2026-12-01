/*
 * <stdiostr.h>: the stdiobuf and stdiostream classes, which do stream input and output on a C FILE.
 *
 * The NT 3.51 SDK has the iostream classes of the Microsoft C library
 * from before the C++ standard. This file gives the same names from the
 * standard C++ library, so that old C++ programs compile. The classes are
 * the standard ones, not the old ones: their behavior can be different.
 *
 * Part of clang-retro win32-sdk. scripts/fix-api-headers.sh copies this
 * file into the sysroot. docs/completeness.md tells which headers the
 * Win32 SDKs have and mingw-w64 does not.
 * SPDX-License-Identifier: Apache-2.0 WITH LLVM-exception
 */
#ifndef _RETRO_STDIOSTR_H
#define _RETRO_STDIOSTR_H

#ifndef __cplusplus
#error <stdiostr.h> is a C++ header
#endif

#include <stdio.h>
#include <iostream.h>

/* A stream buffer that reads and writes a C FILE. It keeps no buffer of
   its own, so it mixes correctly with the stdio functions on the same
   FILE. */
class stdiobuf : public std::streambuf {
public:
  /* Makes a buffer for the FILE f. The buffer does not close f. */
  explicit stdiobuf(FILE *f) : _str(f) {}
  /* Returns the FILE of the buffer. */
  FILE *stdiofile() { return _str; }
  /* Sets the stdio buffer sizes of the FILE (the old interface had separate
     read and write sizes; stdio has one buffer, so the larger size is
     used). Returns 0 if it succeeds, EOF if not. */
  int setrwbuf(int _rsize, int _wsize)
  {
    int n = _rsize > _wsize ? _rsize : _wsize;
    return setvbuf(_str, 0, n > 0 ? _IOFBF : _IONBF, n > 0 ? n : 0) ? EOF : 0;
  }

protected:
  /* Writes one character to the FILE. */
  virtual int_type overflow(int_type c)
  {
    if (traits_type::eq_int_type(c, traits_type::eof()))
      return traits_type::not_eof(c);
    return fputc(c, _str) == EOF ? traits_type::eof() : c;
  }
  /* Writes a block of characters to the FILE. */
  virtual std::streamsize xsputn(const char *s, std::streamsize n)
  {
    return (std::streamsize)fwrite(s, 1, (size_t)n, _str);
  }
  /* Returns the next character of the FILE and leaves it in the FILE. */
  virtual int_type underflow()
  {
    int c = fgetc(_str);
    if (c != EOF)
      ungetc(c, _str);
    return c == EOF ? traits_type::eof() : traits_type::to_int_type((char)c);
  }
  /* Reads the next character of the FILE. */
  virtual int_type uflow()
  {
    int c = fgetc(_str);
    return c == EOF ? traits_type::eof() : traits_type::to_int_type((char)c);
  }
  /* Puts a character back into the FILE. */
  virtual int_type pbackfail(int_type c)
  {
    if (traits_type::eq_int_type(c, traits_type::eof()))
      return traits_type::eof();
    return ungetc(c, _str) == EOF ? traits_type::eof() : c;
  }
  /* Moves the position of the FILE. */
  virtual pos_type seekoff(off_type off, std::ios_base::seekdir dir,
                           std::ios_base::openmode = std::ios_base::in |
                                                     std::ios_base::out)
  {
    int whence = dir == std::ios_base::beg ? SEEK_SET :
                 dir == std::ios_base::cur ? SEEK_CUR : SEEK_END;
    if (fseek(_str, (long)off, whence))
      return pos_type(off_type(-1));
    return pos_type(off_type(ftell(_str)));
  }
  /* Moves the FILE to an absolute position. */
  virtual pos_type seekpos(pos_type pos, std::ios_base::openmode m =
                               std::ios_base::in | std::ios_base::out)
  {
    return seekoff(off_type(pos), std::ios_base::beg, m);
  }
  /* Flushes the FILE. */
  virtual int sync() { return fflush(_str) ? -1 : 0; }

private:
  FILE *_str;
};

/* An input and output stream on a C FILE. */
class stdiostream : public std::iostream {
public:
  /* Makes a stream for the FILE f. The stream does not close f. */
  explicit stdiostream(FILE *f) : std::iostream(0), _buf(f) { std::ios::rdbuf(&_buf); }
  /* Returns the stdiobuf of the stream. */
  stdiobuf *rdbuf() const { return const_cast<stdiobuf *>(&_buf); }

private:
  stdiobuf _buf;
};

#endif
