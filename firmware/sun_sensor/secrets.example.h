#pragma once
#define THINGNAME "ESP32_Mini_Janta"
// Example secrets file. These are fake values so the code builds without real passwords.
// To use real WiFi: copy this file to secrets.h in the same folder and put your values there.
// Git ignores secrets.h, so real passwords never get uploaded.

constexpr char WIFI_SSID[] = "";
constexpr char WIFI_PASSWORD[] = "";
const char AWS_IOT_ENDPOINT[] = "";

static const char AWS_CERT_CA[] PROGMEM = R"EOF(
-----BEGIN CERTIFICATE-----

-----END CERTIFICATE-----
)EOF";

// Device Certificate (xxxxxx-certificate.pem.crt)
static const char AWS_CERT_CRT[] PROGMEM = R"KEY(
-----BEGIN CERTIFICATE-----

-----END CERTIFICATE-----
)KEY";

// Device Private Key (xxxxxx-private.pem.key)
static const char AWS_CERT_PRIVATE[] PROGMEM = R"KEY(
-----BEGIN RSA PRIVATE KEY-----

-----END RSA PRIVATE KEY-----
)KEY";
