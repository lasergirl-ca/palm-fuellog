/* Included first in every suite of the core self-test: main is renamed per
 * suite and printf collected (see the generated build/suites/suite_*.c);
 * this declares where the output goes. */
#ifndef FUELLOG_CT_H
#define FUELLOG_CT_H
int ct_printf(const char *fmt, ...);
#endif
