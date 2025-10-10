#include "schemeValidator.h"
#include <stddef.h>   

static inline bool low(char c) 
{ 
  return (c >= 'a' && c <= 'z'); 
}
static inline bool high(char c)
 { 
  return (c >= 'A' && c <= 'Z'); 
}

bool isAlpha(char c)
 {
    return low(c) || high(c);
}

bool isDigit(char c)
 {
    return (c >= '0' && c <= '9');
}

bool isSpecial(char c)
 {
    return (c == '+' || c == '-' || c == '.');
}

// int schemeValidator(char scheme[]) 
// {
//     if (scheme == NULL || scheme[0] == '\0') return -1;
//     char c0 = scheme[0];
//     if (!isAlpha(c0)) return -1;
//     bool l = low(c0);
//     bool u = high(c0);
//     for (int i = 1; scheme[i] != '\0'; i++)
//      {
//         char c = scheme[i];
//         if (!(isAlpha(c) || isDigit(c) || isSpecial(c)))
//          {
//             return -1;
//         }
//         if (low(c)) l = true;
//         if (high(c)) u = true;
//     }
//     return (l && u) ? 1 : 0;
// }

int schemeValidator(char scheme[]) {
    if (scheme == NULL || scheme[0] == '\0') return -1;

    char charatzero = scheme[0];
    if (!isAlpha(charatzero)) return -1;

    bool u = high(charatzero);
    bool l = low(charatzero);

    for (int i = 1; scheme[i] != '\0'; i++) 
    {
        char c = scheme[i];
        if (!(isAlpha(c) || isDigit(c) || isSpecial(c)))
         {
            return -1;
        }
        if (high(c)) u = true;
        if (low(c)) l = true;
    }

    // return u ? 1 : 0;
    return (l && u) ? 1 : 0;

}


