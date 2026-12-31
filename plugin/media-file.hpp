// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (C) 2026 Synqframe

#pragma once

#include <QFile>
#include <QString>

// OBS animates a GIF only when its file is named .gif, and the web's storage urls carry no
// extension: a GIF saved as .png stood still on its first frame. So a GIF, told by its first bytes,
// is renamed <name>.gif. Returns the path to open: `path` itself for any other file, or when the
// rename fails (drawn still, as before).
inline QString namedAsGif(const QString &path)
{
  const QString suffix = QStringLiteral(".gif");
  if (path.endsWith(suffix, Qt::CaseInsensitive)) return path;
  const qsizetype dot = path.lastIndexOf(QLatin1Char('.')), slash = path.lastIndexOf(QLatin1Char('/'));
  const QString gif = (dot > slash ? path.left(dot) : path) + suffix;
  if (QFile::exists(gif)) return gif; // the name is the content's sha256: the same file
  {
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly) || file.read(4) != "GIF8") return path;
  }
  return QFile::rename(path, gif) ? gif : path;
}
