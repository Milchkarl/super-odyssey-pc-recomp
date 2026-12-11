// The Action Guide's pages over http://127.0.0.1 (#157): runtime/hle/manual_http.c.
#pragma once

// Serves the folder `root` (extracted/manual) on 127.0.0.1, starting the server the first time. Returns its port, 0
// when it can't run (the caller falls back to a file:// URL). A later call with another root serves that one instead.
int manual_http_start(const char *root);
