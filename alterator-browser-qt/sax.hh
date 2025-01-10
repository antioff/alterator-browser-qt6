#ifndef QT_BROWSER_SAX_HH
#define QT_BROWSER_SAX_HH

#include <QList>
#include <QXmlStreamAttributes>
using Attributes_t=QXmlStreamAttributes;

//input command
struct alCommand
{
	QString value_;
	Attributes_t attrs_;
};

//input request
struct alRequest
{
	~alRequest()
	{
		qDeleteAll(commands_.begin(), commands_.end());
      		commands_.clear();
	}

	QList<alCommand*> commands_;
	Attributes_t attrs_;
};


alRequest readRequest();

#endif
