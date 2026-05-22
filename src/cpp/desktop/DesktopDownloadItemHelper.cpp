/*
 * DesktopDownloadItemHelper.cpp
 *
 * Copyright (C) 2022 by Posit Software, PBC
 *
 * Unless you have received this program directly from Posit Software pursuant
 * to the terms of a commercial license agreement with Posit Software, then
 * this program is licensed to you under the terms of version 3 of the
 * GNU Affero General Public License. This program is distributed WITHOUT
 * ANY EXPRESS OR IMPLIED WARRANTY, INCLUDING THOSE OF NON-INFRINGEMENT,
 * MERCHANTABILITY OR FITNESS FOR A PARTICULAR PURPOSE. Please refer to the
 * AGPL (http://www.gnu.org/licenses/agpl-3.0.txt) for more details.
 *
 */

#include "DesktopDownloadItemHelper.hpp"

#include <QDebug>

namespace rstudio {
namespace desktop {

DownloadHelper* DownloadHelper::manageDownload(
      QWebEngineDownloadRequest* item,
      const QString& path)
{
   DownloadHelper* helper = new DownloadHelper(item);
   QFileInfo filepath = QFileInfo(path);
   item->setDownloadDirectory(filepath.dir().absolutePath());
   item->setDownloadFileName(filepath.fileName());
   item->accept();
   return helper;
}

DownloadHelper::DownloadHelper(QWebEngineDownloadRequest* item)
{
//Replace w {total,received]byteschanged if needed
//   connect(item, &QWebEngineDownloadRequest::downloadProgress,
//           this,  &DownloadHelper::onDownloadProgress);
   
   connect(item, &QWebEngineDownloadRequest::isFinishedChanged,
           this, &DownloadHelper::onFinished);
   
   connect(item, &QWebEngineDownloadRequest::isPausedChanged,
           this, &DownloadHelper::onPausedChanged);
   
   connect(item, &QWebEngineDownloadRequest::stateChanged,
           this, &DownloadHelper::onStateChanged);
}

void DownloadHelper::onDownloadProgress(qint64 bytesReceived, qint64 bytesTotal)
{
}

void DownloadHelper::onFinished()
{
      deleteLater();
}

void DownloadHelper::onPausedChanged()
{
}

void DownloadHelper::onStateChanged(QWebEngineDownloadRequest::DownloadState state)
{
}

} // namespace desktop
} // namespace rstudio
