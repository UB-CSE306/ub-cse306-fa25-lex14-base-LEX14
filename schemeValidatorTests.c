#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "schemeValidator.h"
#include <criterion/criterion.h>


void runtest(char *input, int expected);

// Tests

Test(coverage, test00) {  runtest("4",-1);  }

void runtest(char *input, int expected) {
  int actual = schemeValidator(input);
  cr_assert_eq(expected,actual);
}




// Tests that check behavior 

Test(behav, ascii_check)
{
  cr_assert_eq(schemeValidator("åbc"), -1);
}

Test(behav, starts_with_digit_is_invalid) 
{
  cr_assert_eq(schemeValidator("4"), -1);
}

// Will check for empty string 
Test(behav, chekcfor_empty_string) 
{
  cr_assert_eq(schemeValidator(""), -1);
}

Test(behav, underscore_invalid) 
{
  cr_assert_eq(schemeValidator("h_ttp"), -1);
}

Test(behav, isSpecial) 
{
  cr_assert_eq(schemeValidator("+abc"), -1);
  cr_assert_eq(schemeValidator(".abc"), -1);
  cr_assert_eq(schemeValidator("-abc"), -1);
}


// Will check for NULL 
Test(behav, checkforNULL) 
{
  cr_assert_eq(schemeValidator("http"), 0);
  cr_assert_eq(schemeValidator("a"), 0);
  cr_assert_eq(schemeValidator("scheme1"), 0);
}

// check for uppercase letters
Test(behav, checkforany_uppercase) 
{
  cr_assert_eq(schemeValidator("hTtP"), 1);
  cr_assert_eq(schemeValidator("HTTP"), 1);
  cr_assert_eq(schemeValidator("MailTo"), 1);
}

Test(behav, seetheTail) 
{
  cr_assert_eq(schemeValidator("a+.-0"), 0);
  cr_assert_eq(schemeValidator("Z-9."), 1);
}






// Reference: I took this class last semester so I know what to do