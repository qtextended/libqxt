#include "qxtwebfolderservice.h"
#include "qxtwebevent.h"
#include <QDir>
#include <QFile>
#include <QMimeDatabase>

#ifndef QXT_DOXYGEN_RUN
class QxtWebFolderServicePrivate : public QxtPrivate<QxtWebFolderService>
{
public:
  QxtWebFolderServicePrivate() : defaultPath("index.html") {}

  QString root;
  QString defaultPath;
};
#endif

QxtWebFolderService::QxtWebFolderService(const QString& root, QxtAbstractWebSessionManager* sm, QObject* parent)
: QxtAbstractWebService(sm, parent)
{
  QXT_INIT_PRIVATE(QxtWebFolderService);
  qxt_d().root = root;
}

QString QxtWebFolderService::defaultPath() const
{
  return qxt_d().defaultPath;
}

void QxtWebFolderService::setDefaultPath(const QString& path)
{
  qxt_d().defaultPath = path;
}

void QxtWebFolderService::pageRequestedEvent(QxtWebRequestEvent* event)
{
  QDir dir(qxt_d().root);
  QString path = event->url.path();
  while (path.startsWith("/")) {
    path.remove(0, 1);
  }
  if (path.isEmpty()) {
    path = qxt_d().defaultPath;
  }
  path = dir.absoluteFilePath(path);
  if (dir.relativeFilePath(path).startsWith("../") || !QFile::exists(path)) {
    pageNotFound(event);
    return;
  }

  QFile* file = new QFile(path, this);
  if (!file->open(QIODevice::ReadOnly)) {
    delete file;
    pageNotFound(event);
    return;
  }

  QxtWebPageEvent* response = new QxtWebPageEvent(event->sessionID, event->requestID, file);
  response->streaming = false;
  response->contentType = QMimeDatabase().mimeTypeForFile(path).name().toUtf8();
  postEvent(response);
}

void QxtWebFolderService::pageNotFound(QxtWebRequestEvent* event)
{
  postEvent(new QxtWebErrorEvent(event->sessionID, event->requestID, 404, "<h1>Not Found</h1>"));
}
