#ifndef INISECTIONSTORE_H
#define INISECTIONSTORE_H

#include <Arduino.h>
#include <map>
#include <vector>

typedef std::map<String, String> IniSection;
typedef std::map<String, IniSection> IniDocument;

class IniSectionStore
{
public:
  void clear();

  // Parses [section] blocks from rawContent and writes all lines before the first [section] into legacyOut
  void parse(const String& rawContent, String& legacyOut);

  bool hasSection(const String& section) const;
  bool hasKey(const String& section, const String& key) const;
  std::vector<String> getSectionNames() const;
  const IniSection& getSection(const String& section) const;

  String getString(const String& section, const String& key, const String& defaultVal = "") const;
  int32_t getInt(const String& section, const String& key, int32_t defaultVal = 0) const;
  float getFloat(const String& section, const String& key, float defaultVal = 0.0f) const;
  bool getBool(const String& section, const String& key, bool defaultVal = false) const;

private:
  IniDocument _sections;
  static const IniSection _emptySection;

  String stripInlineCommentAndQuotes(const String& rawVal) const;
};

#endif // INISECTIONSTORE_H

