#include "meshglwidget3D.h"
#include "qtgtcg.h"
#include <QApplication>
#include <QCryptographicHash>
#include <QDebug>
#include <QImage>
#include <QOpenGLContext>
#include <QSet>
#include <QSurfaceFormat>
#include <QTimer>
int main(int argc, char *argv[]) {
    QSurfaceFormat format;
    format.setVersion(3, 3);
    format.setProfile(QSurfaceFormat::CoreProfile);
    format.setDepthBufferSize(24);
    format.setStencilBufferSize(8);
    format.setSamples(4);
    QSurfaceFormat::setDefaultFormat(format);
    QApplication app(argc, argv);
    QtGTCG window;
    window.show();
    if (app.arguments().contains("--smoke-test")) {
        QTimer::singleShot(1200, &window, [&]() {
            auto views = window.findChildren<MeshGLWidget3D *>();
            bool ok = views.size() == 4;
            QSet<QByteArray> images;
            for (auto *view : views) {
                QImage image = view->grabFramebuffer().convertToFormat(QImage::Format_RGBA8888);
                bool varied = false;
                if (!image.isNull()) {
                    QRgb first = image.pixel(0, 0);
                    for (int y = 0; y < image.height() && !varied; y += 3)
                        for (int x = 0; x < image.width(); x += 3)
                            if (image.pixel(x, y) != first) {
                                varied = true;
                                break;
                            }
                    images.insert(QCryptographicHash::hash(
                        QByteArray(reinterpret_cast<const char *>(image.constBits()),
                                   int(image.sizeInBytes())),
                        QCryptographicHash::Sha256));
                }
                view->makeCurrent();
                GLenum error = view->context() ? view->context()->functions()->glGetError()
                                               : GL_INVALID_OPERATION;
                if (view == views.first() && view->context()) {
                    auto *gl = view->context()->functions();
                    qInfo() << "OpenGL:"
                            << reinterpret_cast<const char *>(gl->glGetString(GL_VERSION));
                    qInfo() << "Renderer:"
                            << reinterpret_cast<const char *>(gl->glGetString(GL_RENDERER));
                }
                view->doneCurrent();
                ok = ok && view->rendererReady() && varied && error == GL_NO_ERROR;
                qInfo().noquote() << view->objectName() << "ready=" << view->rendererReady()
                                  << "draws=" << view->drawCount() << "nonblank=" << varied
                                  << "GL error=" << error << view->rendererError();
            }
            ok = ok && images.size() == 4;
            int flag = app.arguments().indexOf("--screenshot");
            if (flag >= 0 && flag + 1 < app.arguments().size())
                ok = window.grab().save(app.arguments()[flag + 1]) && ok;
            qInfo() << "Distinct view images:" << images.size()
                    << "Smoke test:" << (ok ? "PASS" : "FAIL");
            app.exit(ok ? 0 : 1);
        });
    }
    return app.exec();
}
