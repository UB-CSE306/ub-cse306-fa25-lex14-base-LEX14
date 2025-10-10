#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include "schemeValidator.h"
#include <criterion/criterion.h>


void runtest(char *input, int expected);

// Tests for coverage

Test(coverage, test00) {  runtest("4",-1);  }

void runtest(char *input, int expected) 
{
  int actual = schemeValidator(input);
  cr_assert_eq(expected,actual);
}


// Test for isAlpha function
Test(seeifcorrect, isAlpha_cases) 
{
    cr_expect(isAlpha('a'));
    cr_expect(isAlpha('z'));
    cr_expect(isAlpha('A'));
    cr_expect(isAlpha('Z'));
    cr_expect(!isAlpha('0'));
    cr_expect(!isAlpha('+'));
}


// Test for isDigit function
Test(seeifcorrect, check_isDigit)
 {
    for (char c = '0'; c <= '9'; c++) cr_expect(isDigit(c));
    cr_expect(!isDigit('a'));
    cr_expect(!isDigit('/'));
}


// Tests for isSpecial function
Test(seeifcorrect, isSpecial_cases)
 {
    cr_expect(isSpecial('+'));
    cr_expect(isSpecial('-'));
    cr_expect(isSpecial('.'));
    cr_expect(!isSpecial('_'));
    cr_expect(!isSpecial(':'));
    cr_expect(!isSpecial(' '));
}


// Tests for schemeValidator function
Test(seeifcorrect, allthecases) 
{
    cr_expect_eq(schemeValidator("a"), 0);        
    cr_expect_eq(schemeValidator("A"), 0);        
    cr_expect_eq(schemeValidator("Aa"), 1);       
    cr_expect_eq(schemeValidator("aA"), 1);       
    cr_expect_eq(schemeValidator("ABC"), 0);     
    cr_expect_eq(schemeValidator("abc"), 0);     
}

Test(seeifcorrect, lookingfor_invalid_inputs) 
{
    cr_expect_eq(schemeValidator(NULL), -1);
    cr_expect_eq(schemeValidator(""), -1);
    cr_expect_eq(schemeValidator("1http"), -1);  
    cr_expect_eq(schemeValidator("h http"), -1);  
    cr_expect_eq(schemeValidator("h@"), -1); 
    cr_expect_eq(schemeValidator("h_ttp"), -1);
    cr_expect_eq(schemeValidator("h!ttp"), -1);
    cr_expect_eq(schemeValidator("h#ttp"), -1);     
}

Test(seeifcorrect, theTails) 
{
    cr_expect_eq(schemeValidator("h1"), 0);
    cr_expect_eq(schemeValidator("h+"), 0);
    cr_expect_eq(schemeValidator("h-"), 0);
    cr_expect_eq(schemeValidator("h."), 0);
    cr_expect_eq(schemeValidator("H+.-9a"), 1); 
    cr_expect_eq(schemeValidator("H+.-9A"), 0);
    cr_expect_eq(schemeValidator("H+.-9"), 0);  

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
  cr_assert_eq(schemeValidator("HTTP"), 0);
  cr_assert_eq(schemeValidator("MailTo"), 1);
}

Test(behav, seetheTail) 
{
  cr_assert_eq(schemeValidator("a+.-0"), 0);
  cr_assert_eq(schemeValidator("Z-9."), 0);
}









// Reference: I took this class last semester so I know what to do