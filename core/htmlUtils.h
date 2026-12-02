#ifndef HTML_UTILS_H
#define HTML_UTILS_H

#include <string>

using namespace std;

inline string escapeHtml(const string& text) {
	string result;
	result.reserve(text.size());

	for (char symbol : text) {
		switch (symbol) {
		case '&':
			result += "&amp;";
			break;
		case '<':
			result += "&lt;";
			break;
		case '>':
			result += "&gt;";
			break;
		case '"':
			result += "&quot;";
			break;
		case '\'':
			result += "&#39;";
			break;
		default:
			result += symbol;
			break;
		}
	}

	return result;
}

inline string encodeBase64(const string& bytes) {
  const string alphabet =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789+/";

  string result;

  for (size_t i = 0; i < bytes.size();) {
    const size_t remaining = bytes.size() - i;

    const unsigned char first = bytes[i++];
    unsigned char second = 0;
    unsigned char third = 0;

    if (remaining > 1) {
      second = bytes[i++];
    }

    if (remaining > 2) {
      third = bytes[i++];
    }

    result += alphabet[first >> 2];

    result += alphabet[((first & 0x03U) << 4) | (second >> 4)];

    result += remaining > 1
      ? alphabet[((second & 0x0fU) << 2) | (third >> 6)] : '=';

    result += remaining > 2
      ? alphabet[third & 0x3fU] : '=';
  }

  return result;
}

#endif