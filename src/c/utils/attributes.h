/**
 * @file attributes.h
 * @author SheyDenis@users.noreply.github.com
 * @brief Compiler annotation macros.
 * @date 12026-12-26
 *
 */

#ifndef YAWW_ATTRIBUTES_H_
#define YAWW_ATTRIBUTES_H_

#ifndef MAYBE_UNUSED
/**
 * @brief Silences the unused warning for one variable or parameter.
 *
 * Use as a statement: `MAYBE_UNUSED(context);`. Taking the address makes a missing argument, a literal or any other
 * non-lvalue a compile error, and never reads the variable. `register` variables and bit-fields don't work.
 *
 * @param v The variable.
 */
#define MAYBE_UNUSED(v) ((void)&(v))
#endif  // MAYBE_UNUSED

#endif  // YAWW_ATTRIBUTES_H_
