// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Synqframe

// A downloaded GIF gets the .gif name OBS needs to animate it (media-file.hpp). Qt only, no OBS.
#include "media-file.hpp"

#include "check.hpp"

#include <QTemporaryDir>

int main()
{
  QTemporaryDir directory;
  CHECK(directory.isValid());
  const auto write = [&directory](const char *name, const QByteArray &bytes) {
    const QString path = directory.filePath(QString::fromLatin1(name));
    QFile file(path);
    CHECK(file.open(QIODevice::WriteOnly) && file.write(bytes) == bytes.size());
    return path;
  };

  // A GIF saved as .png is renamed, once; asked again by its old name, the renamed file is found.
  const QString gif = write("a1.png", "GIF89a rest");
  CHECK(namedAsGif(gif) == directory.filePath(QStringLiteral("a1.gif")));
  CHECK(!QFile::exists(gif) && QFile::exists(directory.filePath(QStringLiteral("a1.gif"))));
  CHECK(namedAsGif(gif) == directory.filePath(QStringLiteral("a1.gif")));

  // Any other file, one named .gif already, and one not there yet: as they are.
  const QString png = write("b2.png", QByteArray::fromHex("89504e470d0a1a0a"));
  CHECK(namedAsGif(png) == png && QFile::exists(png));
  const QString named = write("c3.gif", "GIF87a rest");
  CHECK(namedAsGif(named) == named && QFile::exists(named));
  const QString missing = directory.filePath(QStringLiteral("d4.png"));
  CHECK(namedAsGif(missing) == missing);
  return failures ? 1 : 0;
}
