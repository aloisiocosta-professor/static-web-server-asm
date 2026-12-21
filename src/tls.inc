/* Opaque library storage. Build checks object sizes before linking.
   HTTPS uses only the main thread so the library's PSA state is not
   accessed concurrently. All crypto and TLS operations are library calls. */
.bss
.balign 64
tlsconfig: .zero 65536
tlssession: .zero 65536
tlsentropy: .zero 65536
tlsrng: .zero 65536
tlscert: .zero 65536
tlskey: .zero 65536
.data
.balign 8
rngaddr: .quad 0
.text
 L(R,tlsarg)
 Z(spawnworker)
 L(A,tlsarg)
 P(B,falseval)
 CALL(strcmp)
 EQ(0,spawnworker)
 L(A,tlsarg)
 P(B,trueval)
 CALL(strcmp)
 EQ(0,tlsstartup)
 J(invalidargs)
tlsstartup:
 L(R,certarg)
 Z(invalidargs)
 L(R,keyarg)
 Z(invalidargs)
 I(R,1)
 S(tlson)
#ifndef _WIN32
 I(A,13)
 I(B,1)
 CALL(signal)
#endif
#define REQUIRE_OK(tag) EQ(0,tag) ; J(fail) ; tag:
 CALL(psa_crypto_init)
 REQUIRE_OK(psa_ready)
 P(A,tlsconfig)
 CALL(mbedtls_ssl_config_init)
 P(A,tlssession)
 CALL(mbedtls_ssl_init)
 P(A,tlsentropy)
 CALL(mbedtls_entropy_init)
 P(A,tlsrng)
 CALL(mbedtls_ctr_drbg_init)
 P(A,tlscert)
 CALL(mbedtls_x509_crt_init)
 P(A,tlskey)
 CALL(mbedtls_pk_init)
 P(A,tlsrng)
 P(B,mbedtls_entropy_func)
 P(C,tlsentropy)
 I(D,0)
 EXTRAS(zeroarg,zeroarg)
 CALL(mbedtls_ctr_drbg_seed)
 REQUIRE_OK(rng_ready)
 P(A,tlscert)
 L(B,certarg)
 CALL(mbedtls_x509_crt_parse_file)
 REQUIRE_OK(cert_ready)
 P(R,tlsrng)
 S(rngaddr)
 P(A,tlskey)
 L(B,keyarg)
 I(C,0)
 P(D,mbedtls_ctr_drbg_random)
 EXTRAS(rngaddr,zeroarg)
 CALL(mbedtls_pk_parse_keyfile)
 REQUIRE_OK(key_ready)
 P(A,tlsconfig)
 I(B,1)
 I(C,0)
 I(D,0)
 CALL(mbedtls_ssl_config_defaults)
 REQUIRE_OK(config_ready)
 P(A,tlsconfig)
 P(B,mbedtls_ctr_drbg_random)
 P(C,tlsrng)
 CALL(mbedtls_ssl_conf_rng)
 P(A,tlsconfig)
 P(B,tlscert)
 P(C,tlskey)
 CALL(mbedtls_ssl_conf_own_cert)
 REQUIRE_OK(creds_ready)
 P(A,tlssession)
 P(B,tlsconfig)
 CALL(mbedtls_ssl_setup)
 REQUIRE_OK(tls_ready)
 J(nextclient)
