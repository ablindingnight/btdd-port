/* ROM-free unit tests for the launcher Check & Upgrade engine (SHA-256, host allowlist, GitHub JSON asset
 * selection for Windows Setup / Windows Portable / Linux x86_64 / Linux aarch64, SHA256SUMS fallback,
 * version comparison, and unzip_extract_all Zip-Slip protection). Optional `--live` queries GitHub live. */
#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200809L
#endif
#include "launcher/unzip.h"
#include "launcher/update.h"
#include "platform/http_get.h"
#include "rom/sha256.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_fail = 0;

static void check(int cond, const char *msg)
{
    if (cond)
        printf("ok  : %s\n", msg);
    else {
        printf("FAIL: %s\n", msg);
        g_fail++;
    }
}

static void put16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)(v >> 8);
}

static void put32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)((v >> 8) & 0xFFu);
    p[2] = (uint8_t)((v >> 16) & 0xFFu);
    p[3] = (uint8_t)((v >> 24) & 0xFFu);
}

/* Build a minimal 1-entry stored ZIP in memory for unzip_extract_all tests. */
static size_t make_tiny_zip(uint8_t *buf, const char *name, const char *payload)
{
    uint16_t nlen = (uint16_t)strlen(name);
    uint32_t plen = (uint32_t)strlen(payload);
    size_t pos = 0, cd_off;

    /* Local file header */
    put32(buf + pos, 0x04034b50u); pos += 4;
    put16(buf + pos, 20); pos += 2;
    put16(buf + pos, 0); pos += 2;
    put16(buf + pos, 0); pos += 2; /* stored */
    put16(buf + pos, 0); pos += 2;
    put16(buf + pos, 0); pos += 2;
    put32(buf + pos, 0); pos += 4;
    put32(buf + pos, plen); pos += 4;
    put32(buf + pos, plen); pos += 4;
    put16(buf + pos, nlen); pos += 2;
    put16(buf + pos, 0); pos += 2;
    memcpy(buf + pos, name, nlen); pos += nlen;
    memcpy(buf + pos, payload, plen); pos += plen;

    cd_off = pos;
    /* Central directory header */
    put32(buf + pos, 0x02014b50u); pos += 4;
    put16(buf + pos, 20); pos += 2;
    put16(buf + pos, 20); pos += 2;
    put16(buf + pos, 0); pos += 2;
    put16(buf + pos, 0); pos += 2;
    put16(buf + pos, 0); pos += 2;
    put16(buf + pos, 0); pos += 2;
    put32(buf + pos, 0); pos += 4;
    put32(buf + pos, plen); pos += 4;
    put32(buf + pos, plen); pos += 4;
    put16(buf + pos, nlen); pos += 2;
    put16(buf + pos, 0); pos += 2;
    put16(buf + pos, 0); pos += 2;
    put16(buf + pos, 0); pos += 2;
    put16(buf + pos, 0); pos += 2;
    put32(buf + pos, 0); pos += 4;
    put32(buf + pos, 0); pos += 4;
    memcpy(buf + pos, name, nlen); pos += nlen;

    /* End of central directory */
    put32(buf + pos, 0x06054b50u); pos += 4;
    put16(buf + pos, 0); pos += 2;
    put16(buf + pos, 0); pos += 2;
    put16(buf + pos, 1); pos += 2;
    put16(buf + pos, 1); pos += 2;
    put32(buf + pos, (uint32_t)(pos - cd_off - 12)); pos += 4;
    put32(buf + pos, (uint32_t)cd_off); pos += 4;
    put16(buf + pos, 0); pos += 2;
    return pos;
}

int main(int argc, char **argv)
{
    Sha256 s;
    uint8_t dig[32];
    char hex[65];
    UpdateRelease rel;
    uint8_t zbuf[512];
    size_t zlen;

    check(!update_blocks_play(UPD_IDLE) && !update_blocks_play(UPD_CHECKING) && !update_blocks_play(UPD_ERROR),
          "background checks and retryable errors allow Play");
    check(update_blocks_play(UPD_FETCHING) && update_blocks_play(UPD_DOWNLOADING) &&
              update_blocks_play(UPD_VERIFYING) && update_blocks_play(UPD_APPLYING) &&
              update_blocks_play(UPD_READY_TO_QUIT),
          "cached metadata through handoff excludes Play");

    /* 0. RecompLauncher external update management gate (RECOMPLAUNCHER=1 disables all self-updates) */
    {
#ifdef _WIN32
        _putenv_s("RECOMPLAUNCHER", "");
        check(!update_managed_externally(), "update_managed_externally is false when RECOMPLAUNCHER unset");
        _putenv_s("RECOMPLAUNCHER", "0");
        check(!update_managed_externally(), "update_managed_externally is false when RECOMPLAUNCHER=0");
        _putenv_s("RECOMPLAUNCHER", "1");
        check(update_managed_externally(), "update_managed_externally is true when RECOMPLAUNCHER=1");
        _putenv_s("RECOMPLAUNCHER", "");
#else
        unsetenv("RECOMPLAUNCHER");
        check(!update_managed_externally(), "update_managed_externally is false when RECOMPLAUNCHER unset");
        setenv("RECOMPLAUNCHER", "0", 1);
        check(!update_managed_externally(), "update_managed_externally is false when RECOMPLAUNCHER=0");
        setenv("RECOMPLAUNCHER", "1", 1);
        check(update_managed_externally(), "update_managed_externally is true when RECOMPLAUNCHER=1");
        unsetenv("RECOMPLAUNCHER");
#endif
    }

    /* 1. SHA-256 NIST vectors */
    sha256_init(&s);
    sha256_final(&s, dig);
    sha256_hex(dig, hex);
    check(strcmp(hex, "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855") == 0,
          "sha256 empty string matches NIST vector");

    sha256_init(&s);
    sha256_update(&s, "abc", 3);
    sha256_final(&s, dig);
    sha256_hex(dig, hex);
    check(strcmp(hex, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") == 0,
          "sha256 'abc' matches NIST vector");

    /* 2. HTTPS host allowlist */
    check(http_url_allowed("https://github.com/ablindingnight/btdd-port/releases/download/v0.4.0/foo.zip") == 1,
          "allowlist permits github.com https");
    check(http_url_allowed("https://objects.githubusercontent.com/github-production-release-asset/123") == 1,
          "allowlist permits objects.githubusercontent.com https");
    check(http_url_allowed("http://github.com/ablindingnight/btdd-port/foo.zip") == 0,
          "allowlist rejects plain http");
    check(http_url_allowed("https://evil.com/github.com/foo.zip") == 0,
          "allowlist rejects untrusted host");
    check(http_url_allowed("https://github.com@evil.com/foo.zip") == 0,
          "allowlist rejects userinfo bypass");
    check(http_url_allowed("https://github.com:8443/foo.zip") == 0,
          "allowlist rejects custom port");

    /* 3. Version comparison */
    check(update_newer("v0.5.0", "0.4.0") == 1, "v0.5.0 > 0.4.0");
    check(update_newer("v0.4.1", "0.4.0") == 1, "v0.4.1 > 0.4.0");
    check(update_newer("v0.4.0", "0.4.0") == 0, "v0.4.0 == 0.4.0");
    check(update_newer("v0.3.1", "0.4.0") == 0, "v0.3.1 < 0.4.0");

    /* 4. Multi-platform GitHub release JSON parsing */
    {
        const char *sample =
            "{"
            "\"tag_name\":\"v0.5.0\","
            "\"assets\":["
            "  {\"name\":\"PondToPavement-setup-20261226.exe\",\"size\":6565708,"
            "   \"digest\":\"sha256:AEDE5E8A02DE4776AED46D90617434627365E7AA0D152AAC276302C8A2E29579\","
            "   \"browser_download_url\":\"https://github.com/ablindingnight/btdd-port/releases/download/v0.5.0/PondToPavement-setup-20261226.exe\"},"
            "  {\"name\":\"PondToPavement-portable-20261226.zip\",\"size\":5245348,"
            "   \"browser_download_url\":\"https://github.com/ablindingnight/btdd-port/releases/download/v0.5.0/PondToPavement-portable-20261226.zip\"},"
            "  {\"name\":\"PondToPavement-linux-x86_64-20261226.tar.gz\",\"size\":5825161,"
            "   \"digest\":\"sha256:0de9b23a9e130108aa105ad5e60a8bd7d734846451a8002c53fa485178a81433\","
            "   \"browser_download_url\":\"https://github.com/ablindingnight/btdd-port/releases/download/v0.5.0/PondToPavement-linux-x86_64-20261226.tar.gz\"},"
            "  {\"name\":\"PondToPavement-linux-aarch64-20261226.tar.gz\",\"size\":5714138,"
            "   \"digest\":\"sha256:de23f369010801c77592903ff03a9ba87f3b3a01347b7fd6f2ef7d510135b7d7\","
            "   \"browser_download_url\":\"https://github.com/ablindingnight/btdd-port/releases/download/v0.5.0/PondToPavement-linux-aarch64-20261226.tar.gz\"},"
            "  {\"name\":\"SHA256SUMS.txt\",\"size\":424,"
            "   \"browser_download_url\":\"https://github.com/ablindingnight/btdd-port/releases/download/v0.5.0/SHA256SUMS.txt\"}"
            "]"
            "}";
        check(update_parse_release(sample, UPD_PLAT_WIN_SETUP, &rel) == 0 &&
              strcmp(rel.tag, "v0.5.0") == 0 &&
              strcmp(rel.asset_name, "PondToPavement-setup-20261226.exe") == 0 &&
              rel.asset_size == 6565708u &&
              strcmp(rel.asset_sha256, "aede5e8a02de4776aed46d90617434627365e7aa0d152aac276302c8a2e29579") == 0,
              "parses Windows setup asset + lowercased sha256 digest");

        check(update_parse_release(sample, UPD_PLAT_WIN_PORTABLE, &rel) == 0 &&
              strcmp(rel.asset_name, "PondToPavement-portable-20261226.zip") == 0 &&
              rel.asset_sha256[0] == 0 &&
              strstr(rel.sums_url, "SHA256SUMS.txt") != NULL,
              "parses Windows portable asset + SHA256SUMS fallback URL");

        check(update_parse_release(sample, UPD_PLAT_LINUX_X86_64, &rel) == 0 &&
              strcmp(rel.asset_name, "PondToPavement-linux-x86_64-20261226.tar.gz") == 0 &&
              strcmp(rel.asset_sha256, "0de9b23a9e130108aa105ad5e60a8bd7d734846451a8002c53fa485178a81433") == 0,
              "parses Linux x86_64 asset + digest");

        check(update_parse_release(sample, UPD_PLAT_LINUX_AARCH64, &rel) == 0 &&
              strcmp(rel.asset_name, "PondToPavement-linux-aarch64-20261226.tar.gz") == 0 &&
              strcmp(rel.asset_sha256, "de23f369010801c77592903ff03a9ba87f3b3a01347b7fd6f2ef7d510135b7d7") == 0,
              "parses Linux aarch64 asset + digest");
    }

    /* 4b. Codex P2.1: nested uploader.name before asset.name & truncated JSON rejection */
    {
        const char *reordered =
            "{"
            "\"author\":{\"name\":\"not-a-tag\"},"
            "\"tag_name\":\"v0.5.1\","
            "\"assets\":["
            "  {\"uploader\":{\"login\":\"bot\",\"name\":\"fake-uploader.zip\"},"
            "   \"name\":\"PondToPavement-portable-20261227.zip\","
            "   \"size\":123456,"
            "   \"digest\":\"sha256:0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef\","
            "   \"browser_download_url\":\"https://github.com/ablindingnight/btdd-port/releases/download/v0.5.1/PondToPavement-portable-20261227.zip\"}"
            "]"
            "}";
        const char *truncated =
            "{"
            "\"tag_name\":\"v0.5.1\","
            "\"assets\":["
            "  {\"name\":\"PondToPavement-portable-20261227.zip\","
            "   \"size\":123456,"
            "   \"browser_download_url\":\"https://github.com/ablindingnight/btdd-port/releases/download/v0.5.1/PondToPavement-portable-20261227.zip\"}";
        check(update_parse_release(reordered, UPD_PLAT_WIN_PORTABLE, &rel) == 0 &&
              strcmp(rel.tag, "v0.5.1") == 0 &&
              strcmp(rel.asset_name, "PondToPavement-portable-20261227.zip") == 0 &&
              rel.asset_size == 123456u &&
              strcmp(rel.asset_sha256, "0123456789abcdef0123456789abcdef0123456789abcdef0123456789abcdef") == 0,
              "ignores nested uploader.name before direct-child asset.name");
        check(update_parse_release(truncated, UPD_PLAT_WIN_PORTABLE, &rel) != 0,
              "rejects truncated JSON missing closing array/root");
    }

    /* 5. SHA256SUMS.txt fallback parsing */
    {
        const char *sums =
            "de23f369010801c77592903ff03a9ba87f3b3a01347b7fd6f2ef7d510135b7d7  PondToPavement-linux-aarch64-20261226.tar.gz\n"
            "E206C5A8461E63AF8DDA1CD15FDE4890BEC67E3A20A8F6E67EA3DE643D214A98 *PondToPavement-portable-20261226.zip\r\n";
        check(update_parse_sha256sums(sums, "PondToPavement-portable-20261226.zip", hex) == 0 &&
              strcmp(hex, "e206c5a8461e63af8dda1cd15fde4890bec67e3a20a8f6e67ea3de643d214a98") == 0,
              "parses SHA256SUMS.txt with * prefix and CRLF");
        check(update_parse_sha256sums(sums, "nonexistent.zip", hex) != 0,
              "rejects missing filename in SHA256SUMS.txt");
    }

    /* 6. unzip_extract_all Zip-Slip protection */
    zlen = make_tiny_zip(zbuf, "../escape.txt", "bad");
    check(unzip_extract_all(zbuf, zlen, ".") == -3, "unzip_extract_all rejects ../ path traversal");
    zlen = make_tiny_zip(zbuf, "/abs/escape.txt", "bad");
    check(unzip_extract_all(zbuf, zlen, ".") == -3, "unzip_extract_all rejects leading slash");
    zlen = make_tiny_zip(zbuf, "C:drive.txt", "bad");
    check(unzip_extract_all(zbuf, zlen, ".") == -3, "unzip_extract_all rejects drive colon");
    zlen = make_tiny_zip(zbuf, "trailing_dot./file.txt", "bad");
    check(unzip_extract_all(zbuf, zlen, ".") == -3, "unzip_extract_all rejects Windows trailing-dot segment");
    zlen = make_tiny_zip(zbuf, "file.txt ", "bad");
    check(unzip_extract_all(zbuf, zlen, ".") == -3, "unzip_extract_all rejects Windows trailing-space filename");
    zlen = make_tiny_zip(zbuf, "crc_zero.txt", "forged");
    check(unzip_extract_all(zbuf, zlen, ".") == -2, "unzip_extract_all rejects non-empty entry with zero CRC32");

    /* Optional live GitHub Releases API check */
    if (argc > 1 && strcmp(argv[1], "--live") == 0) {
        char *body = (char *)malloc(128 * 1024);
        int st = body ? http_get(UPDATE_HOST, UPDATE_PATH, UPDATE_AGENT, body, 128 * 1024, 8000) : -1;
        check(st == 200, "live GET /releases/latest returns HTTP 200");
        if (st == 200) {
            check(update_parse_release(body, UPD_PLAT_WIN_SETUP, &rel) == 0 && rel.asset_url[0] &&
                  http_url_allowed(rel.asset_url) && rel.asset_sha256[0],
                  "live v0.4.0 Windows setup asset + sha256 parsed");
            printf("  live setup   : %s (%s) sha256=%.16s...\n", rel.tag, rel.asset_name, rel.asset_sha256);
            check(update_parse_release(body, UPD_PLAT_WIN_PORTABLE, &rel) == 0 && rel.asset_url[0] &&
                  rel.asset_sha256[0],
                  "live v0.4.0 Windows portable asset + sha256 parsed");
            printf("  live portable: %s (%s) sha256=%.16s...\n", rel.tag, rel.asset_name, rel.asset_sha256);
            check(update_parse_release(body, UPD_PLAT_LINUX_X86_64, &rel) == 0 && rel.asset_url[0] &&
                  rel.asset_sha256[0],
                  "live v0.4.0 Linux x86_64 asset + sha256 parsed");
            printf("  live x86_64  : %s (%s) sha256=%.16s...\n", rel.tag, rel.asset_name, rel.asset_sha256);
            check(update_parse_release(body, UPD_PLAT_LINUX_AARCH64, &rel) == 0 && rel.asset_url[0] &&
                  rel.asset_sha256[0],
                  "live v0.4.0 Linux aarch64 asset + sha256 parsed");
            printf("  live aarch64 : %s (%s) sha256=%.16s...\n", rel.tag, rel.asset_name, rel.asset_sha256);
        }
        free(body);
    }

    printf("update_test: %s\n", g_fail ? "FAIL" : "PASS");
    return g_fail ? 1 : 0;
}
