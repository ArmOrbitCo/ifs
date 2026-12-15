#ifndef IFS_PROFILING_H
#define IFS_PROFILING_H

/* //todo: Add timers, counters, GPU traces, and export to external profilers. */

typedef struct ifs_profile_scope ifs_profile_scope;

void ifs_profile_begin(const char *name);
void ifs_profile_end(const char *name);

#endif
