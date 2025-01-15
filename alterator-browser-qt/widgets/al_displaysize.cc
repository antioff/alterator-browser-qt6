#include "al_displaysize.hh"

#include <QGuiApplication>
#ifdef HAVE_X11
#include <X11/Xlib.h>
#endif

alDisplaySize::alDisplaySize(const AlteratorRequestActionAttrs &attr, const QString& id,const QString& parent):
	alWidgetPre<ADisplaySize>(attr,WDisplaySize,id,parent)
{
    QString info_text(tr("unknown"));
#ifdef HAVE_X11
    if( auto *x11Application = qGuiApp->nativeInterface<QNativeInterface::QX11Application>() ) {
	Display *dpy = x11Application->display();
	int scr = DefaultScreen(dpy);
	info_text = QString(QStringLiteral("%1%2%3")).arg(XDisplayWidthMM(dpy,scr)).arg(QString::fromUtf8("×")).arg(XDisplayHeightMM(dpy,scr));
    }
#endif
    wnd_->setText(info_text);
}

void alDisplaySize::setAttr(const QString& name,const QString& value)
{
	alWidget::setAttr(name,value);
}
