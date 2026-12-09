#include "IniSectionStore.h"

const IniSection IniSectionStore::_emptySection;

void IniSectionStore::clear()
{
  _sections.clear();
}

String IniSectionStore::stripInlineCommentAndQuotes(const String& rawVal) const
{
  String val = rawVal;
  bool inSingleQuote = false;
  bool inDoubleQuote = false;
  int commentPos = -1;

  for (int i = 0; i < (int)val.length(); i++)
  {
    char c = val[i];
    if (c == '\'' && !inDoubleQuote)
    {
      inSingleQuote = !inSingleQuote;
    }
    else if (c == '"' && !inSingleQuote)
    {
      inDoubleQuote = !inDoubleQuote;
    }
    else if (!inSingleQuote && !inDoubleQuote)
    {
      if (c == ';' || c == '#')
      {
        commentPos = i;
        break;
      }
      if (c == '/' && (i + 1 < (int)val.length()) && val[i + 1] == '/')
      {
        commentPos = i;
        break;
      }
    }
  }

  if (commentPos >= 0)
  {
    val = val.substring(0, commentPos);
  }

  val.trim();

  if (val.length() >= 2)
  {
    if ((val.startsWith("\"") && val.endsWith("\"")) ||
        (val.startsWith("'") && val.endsWith("'")))
    {
      val = val.substring(1, val.length() - 1);
    }
  }

  return val;
}

void IniSectionStore::parse(const String& rawContent, String& legacyOut)
{
  _sections.clear();
  legacyOut = "";

  String currentSection = "";
  int startIdx = 0;
  int len = rawContent.length();

  while (startIdx < len)
  {
    int endIdx = rawContent.indexOf('\n', startIdx);
    if (endIdx < 0) endIdx = len;

    String rawLine = rawContent.substring(startIdx, endIdx);
    startIdx = endIdx + 1;

    String trimmedLine = rawLine;
    trimmedLine.trim();

    if (trimmedLine.startsWith("[") && trimmedLine.endsWith("]") && trimmedLine.length() > 2)
    {
      currentSection = trimmedLine.substring(1, trimmedLine.length() - 1);
      currentSection.trim();
      _sections[currentSection];
      continue;
    }

    if (currentSection.length() == 0)
    {
      legacyOut += rawLine;
      legacyOut += '\n';
      continue;
    }

    if (trimmedLine.length() == 0 ||
        trimmedLine.startsWith(";") ||
        trimmedLine.startsWith("#") ||
        trimmedLine.startsWith("//"))
    {
      continue;
    }

    int eqIdx = trimmedLine.indexOf('=');
    if (eqIdx > 0)
    {
      String key = trimmedLine.substring(0, eqIdx);
      String val = trimmedLine.substring(eqIdx + 1);
      key.trim();
      val = stripInlineCommentAndQuotes(val);

      if (key.length() > 0)
      {
        _sections[currentSection][key] = val;
      }
    }
  }
}

bool IniSectionStore::hasSection(const String& section) const
{
  return _sections.find(section) != _sections.end();
}

bool IniSectionStore::hasKey(const String& section, const String& key) const
{
  auto secIt = _sections.find(section);
  if (secIt == _sections.end()) return false;
  return secIt->second.find(key) != secIt->second.end();
}

std::vector<String> IniSectionStore::getSectionNames() const
{
  std::vector<String> names;
  names.reserve(_sections.size());
  for (const auto& kv : _sections)
  {
    names.push_back(kv.first);
  }
  return names;
}

const IniSection& IniSectionStore::getSection(const String& section) const
{
  auto secIt = _sections.find(section);
  if (secIt == _sections.end()) return _emptySection;
  return secIt->second;
}

String IniSectionStore::getString(const String& section, const String& key, const String& defaultVal) const
{
  auto secIt = _sections.find(section);
  if (secIt == _sections.end()) return defaultVal;

  auto keyIt = secIt->second.find(key);
  if (keyIt == secIt->second.end()) return defaultVal;

  return keyIt->second;
}

int32_t IniSectionStore::getInt(const String& section, const String& key, int32_t defaultVal) const
{
  String val = getString(section, key, "");
  if (val.length() == 0) return defaultVal;
  return val.toInt();
}

float IniSectionStore::getFloat(const String& section, const String& key, float defaultVal) const
{
  String val = getString(section, key, "");
  if (val.length() == 0) return defaultVal;
  return val.toFloat();
}

bool IniSectionStore::getBool(const String& section, const String& key, bool defaultVal) const
{
  String val = getString(section, key, "");
  if (val.length() == 0) return defaultVal;
  val.toLowerCase();
  if (val == "true" || val == "1" || val == "yes" || val == "on") return true;
  if (val == "false" || val == "0" || val == "no" || val == "off") return false;
  return defaultVal;
}

