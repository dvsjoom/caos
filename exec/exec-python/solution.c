#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

char s[10000];
int pos = 0;
int is_bool = 0;
int is_float = 0;

double my_pow(double a, double b) {
  double x = 1.0;
  for (int i = 0; i < b; i++) {
    x = x * a;
  }
  return x;
}

double my_floor(double x) {
  long long n = (long long)x;
  if (x < n)
    return n - 1;
  return n;
}

double conditional();

void skip() {
  while (isspace(s[pos]))
    pos++;
}


int word(const char *w) {
  skip();
  int n = strlen(w);
  if (strncmp(s + pos, w, n) == 0 && !isalnum(s[pos + n])) {
    pos += n;
    return 1;
  }
  return 0;
}

double expression();

double comparison() {
  double x = expression();
  skip();
  int c = -1;

  if (s[pos] == '=' && s[pos + 1] == '=') {
    pos += 2;
    c = 0;
  } else if (s[pos] == '!' && s[pos + 1] == '=') {
    pos += 2;
    c = 1;
  } else if (s[pos] == '<' && s[pos + 1] == '=') {
    pos += 2;
    c = 2;
  } else if (s[pos] == '>' && s[pos + 1] == '=') {
    pos += 2;
    c = 3;
  } else if (s[pos] == '<') {
    pos++;
    c = 4;
  } else if (s[pos] == '>') {
    pos++;
    c = 5;
  } else
    return x;

  double y = expression();
  is_bool = 1;
  if (c == 0)
    return x == y;
  if (c == 1)
    return x != y;
  if (c == 2)
    return x <= y;
  if (c == 3)
    return x >= y;
  if (c == 4)
    return x < y;
  return x > y;
}

double conditional() {
  double x = comparison();
  int x_bool = is_bool, x_float = is_float;

  if (word("if")) {
    double condition = comparison();

    if (word("else")) {
      is_bool = 0;
      is_float = 0;
      double y = conditional();
      if (condition) {
        is_bool = x_bool;
        is_float = x_float;
        return x;
      }
      return y;
    }
  }

  return x;
}

double factor() {
  skip();

  if (s[pos] == '+') {
    pos++;
    return factor();
  }

  if (s[pos] == '-') {
    pos++;
    double y = factor();
    is_bool = 0;
    return -y;
  }

  if (s[pos] == '(') {
    pos++;
    double x = conditional();
    skip();
    pos++;
    return x;
  }

  if (word("True")) {
    is_bool = 1;
    return 1;
  }

  if (word("False")) {
    is_bool = 1;
    return 0;
  }

  char *end;
  double x = strtod(s + pos, &end);
  pos = end - s;

  return x;
}

double power() {
  double x = factor();
  skip();

  if (s[pos] == '*' && s[pos + 1] == '*') {
    pos += 2;
    double y = power();
    is_bool = 0;
    x = my_pow(x, y);
  }

  return x;
}

double term() {
  double x = power();

  while (1) {
    skip();

    if (s[pos] == '*' && s[pos + 1] != '*') {
      pos++;
      double y = power();
      is_bool = 0;
      x *= y;
    } else if (s[pos] == '/' && s[pos + 1] == '/') {
      pos += 2;
      double y = power();
      is_bool = 0;
      x = my_floor(x / y);
    } else if (s[pos] == '/') {
      pos++;
      double y = power();
      is_bool = 0;
      is_float = 1;
      x /= y;
    } else if (s[pos] == '%') {
      pos++;
      double y = power();
      is_bool = 0;
      x = x - my_floor(x / y) * y;
    } else {
      break;
    }
  }

  return x;
}

double expression() {
  double x = term();

  while (1) {
    skip();

    if (s[pos] == '+') {
      pos++;
      double y = term();
      is_bool = 0;
      x += y;
    } else if (s[pos] == '-') {
      pos++;
      double y = term();
      is_bool = 0;
      x -= y;
    } else {
      break;
    }
  }

  return x;
}

int main() {
  fgets(s, sizeof(s), stdin);

  double x = conditional();

  if (is_bool)
    printf("%s\n", x ? "True" : "False");
  else if (is_float)
    printf(x == (long long)x ? "%.1f\n" : "%.15g\n", x);
  else
    printf("%lld\n", (long long)x);

  return 0;
}