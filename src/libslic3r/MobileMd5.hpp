// Handy Slicer: OpenSSL-compatible MD5 calls on top of Boost, for the mobile build (no OpenSSL).
#pragma once
#ifdef SLIC3R_MOBILE
#include <boost/uuid/detail/md5.hpp>
#include <cstring>

typedef boost::uuids::detail::md5 MD5_CTX;
inline int MD5_Init(MD5_CTX *c) { *c = MD5_CTX(); return 1; }
inline int MD5_Update(MD5_CTX *c, const void *data, size_t len) { c->process_bytes(data, len); return 1; }
inline int MD5_Final(unsigned char *md, MD5_CTX *c)
{
    MD5_CTX::digest_type d;
    c->get_digest(d);
    std::memcpy(md, d, 16);
    return 1;
}
#else
#include <openssl/md5.h>
#endif
