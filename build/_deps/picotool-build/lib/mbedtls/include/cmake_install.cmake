# Install script for directory: /Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/Users/omarhalasa/Pico/cap_worksheet2/build/_deps")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Release")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/Library/Developer/CommandLineTools/usr/bin/objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/mbedtls" TYPE FILE MESSAGE_NEVER PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ FILES
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/aes.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/aesni.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/arc4.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/aria.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/asn1.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/asn1write.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/base64.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/bignum.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/blowfish.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/bn_mul.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/camellia.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ccm.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/certs.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/chacha20.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/chachapoly.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/check_config.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/cipher.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/cipher_internal.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/cmac.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/compat-1.3.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/config.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/config_psa.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/constant_time.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ctr_drbg.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/debug.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/des.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/dhm.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ecdh.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ecdsa.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ecjpake.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ecp.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ecp_internal.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/entropy.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/entropy_poll.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/error.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/gcm.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/havege.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/hkdf.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/hmac_drbg.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/md.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/md2.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/md4.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/md5.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/md_internal.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/memory_buffer_alloc.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/net.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/net_sockets.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/nist_kw.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/oid.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/padlock.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/pem.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/pk.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/pk_internal.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/pkcs11.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/pkcs12.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/pkcs5.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/platform.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/platform_time.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/platform_util.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/poly1305.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/psa_util.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ripemd160.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/rsa.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/rsa_internal.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/sha1.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/sha256.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/sha512.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ssl.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ssl_cache.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ssl_ciphersuites.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ssl_cookie.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ssl_internal.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/ssl_ticket.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/threading.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/timing.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/version.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/x509.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/x509_crl.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/x509_crt.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/x509_csr.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/mbedtls/xtea.h"
    )
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include/psa" TYPE FILE MESSAGE_NEVER PERMISSIONS OWNER_READ OWNER_WRITE GROUP_READ WORLD_READ FILES
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_builtin_composites.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_builtin_primitives.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_compat.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_config.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_driver_common.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_driver_contexts_composites.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_driver_contexts_primitives.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_extra.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_platform.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_se_driver.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_sizes.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_struct.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_types.h"
    "/Users/omarhalasa/Pico/pico-sdk/lib/mbedtls/include/psa/crypto_values.h"
    )
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/Users/omarhalasa/Pico/cap_worksheet2/build/_deps/picotool-build/lib/mbedtls/include/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
