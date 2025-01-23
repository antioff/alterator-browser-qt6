#include <QColorDialog>

#include "al_colorselect.hh"
#include "a_pixmaps.hh"

AColorSelect::AColorSelect(QWidget *parent, const Qt::Orientation):
    AWidget<QWidget>(parent)
{
    setSizePolicy(QSizePolicy::Maximum,QSizePolicy::Maximum);

    lay = new QHBoxLayout(this);
    lineedit = new QLineEdit(this);
    lineedit->setMaxLength(7);
    lineedit->setInputMask(QStringLiteral(">\\#HHHHHH"));
    QSizePolicy pol = lineedit->sizePolicy();
    pol.setHorizontalPolicy(QSizePolicy::Maximum);
    lineedit->setSizePolicy(pol);
    btn = new QPushButton(this);
    btn->setIcon(getPixmap(QStringLiteral("theme:up")));
    pol = btn->sizePolicy();
    pol.setHorizontalPolicy(QSizePolicy::Maximum);
    btn->setSizePolicy(pol);

    lay->addWidget(lineedit);
    lay->addWidget(btn);

    connect(btn, &QPushButton::clicked, this, &AColorSelect::showDialog);
    connect(lineedit, &QLineEdit::textEdited, this, &AColorSelect::onUserEdited);
    connect(lineedit, &QLineEdit::editingFinished, this, &AColorSelect::editingFinished);
}

AColorSelect::~AColorSelect() {}

void AColorSelect::setBtnColor(const QString &txtcolor)
{
    QColor clr(txtcolor);
    if(clr.isValid())
    {
	QPalette pal = btn->palette();
	pal.setColor(QPalette::Button, clr);
	btn->setPalette(pal);
    }
}

void AColorSelect::showDialog()
{
    QColorDialog dialog(this);
    dialog.setWindowTitle(dlg_title);
    dialog.setCurrentColor(QColor(lineedit->text()));
    if( dialog.exec() == QDialog::Accepted )
    {
	setSelected(dialog.selectedColor().name().toUpper());
    }
}

void AColorSelect::setTitle(const QString &title)
{
    dlg_title = title;
}

void AColorSelect::onUserEdited(const QString &sel)
{
    setBtnColor(sel);
    if( sel != old_txt )
    {
	old_txt = sel;
	Q_EMIT changed();
    }
}

void AColorSelect::setSelected(const QString &sel, bool user)
{
    QString old_text = lineedit->text();
    lineedit->setText(sel);
    QString new_text = lineedit->text();
    setBtnColor(sel);
    if( user && old_text != new_text )
    {
	Q_EMIT selected();
	Q_EMIT changed();
    }
}

QString  AColorSelect::selectedColor()
{
    return lineedit->text();
}

// alColorSelect
alColorSelect::alColorSelect(const AlteratorRequestActionAttrs &attr, const QString& id,const QString& parent):
    alWidgetPre<AColorSelect>(attr,WColorSelect,id,parent)
{
}

void alColorSelect::setAttr(const QString& name,const QString& value)
{
    if (QStringLiteral("value") == name)
    {
	wnd_->setSelected(value, false);
    }
    else if (QStringLiteral("title") == name)
    {
	wnd_->setTitle(value);
    }
    else
	alWidget::setAttr(name,value);
}

void alColorSelect::registerEvent(const QString& name)
{
    if ( QStringLiteral("selected") == name )
        connect(wnd_, &AColorSelect::selected, this, &alColorSelect::onSelect);
    else if( QStringLiteral("changed") == name )
	connect(wnd_, &AColorSelect::changed, this, &alColorSelect::onChange);
    else if( QStringLiteral("return-pressed") == name )
	connect(wnd_, &AColorSelect::editingFinished, this, &alColorSelect::onReturn);
}

QString alColorSelect::postData() const
{
    return QString(QStringLiteral(" (value . \"%1\" )")).arg(Utils::simpleQuote(wnd_->selectedColor()));
}
