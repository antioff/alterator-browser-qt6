#include "sax.hh"

#include <QTextCodec>
#include <QTextStream>
#include <QXmlStreamReader>
#include <QtDebug>
#include <iostream>

void DebugPrint(const alRequest& req) {
  // attributes
  std::cerr << "----------------------\n";
  std::cerr << "attributes: \n";
  for (int i = 0; i < req.attrs_.length(); ++i) {
    std::cerr << req.attrs_.at(i).name().toString().toStdString() << " = "
              << req.attrs_.at(i).value().toString().toStdString() << "\n";
  }
  // commands
  for (const alCommand* command : req.commands_) {
    if (command != nullptr) {
      std::cerr << "\ncommand value: " << command->value_.toStdString() << "\n";
      for (int j = 0; j < command->attrs_.length(); ++j) {
        std::cerr << command->attrs_.at(j).name().toString().toStdString()
                  << " = "
                  << command->attrs_.at(j).value().toString().toStdString()
                  << "\n";
      }
    }
  }
  std::cerr << "----------------------\n";
}

alRequest readRequest() {
  alRequest result;
  QTextStream cinStream(stdin);
  QString inputString;
  inputString.reserve(1000);
  QString line;
  // default terminator
  QString root_token = QStringLiteral("</auth-answer>");
  bool root_token_found = false;
  while (cinStream.readLineInto(&line) && !line.isEmpty()) {
    line = line.trimmed();
    inputString.append(line);
    // look for terminator tag
    if (!line.isEmpty() && !root_token_found &&
        line.front() == QStringLiteral("<").front()) {
      int pos = line.indexOf(QStringLiteral(" ").front());
      if (pos > 0) {
        root_token = QStringLiteral("</") + line.mid(1, pos - 1);
        root_token_found = true;
      }
    }
    if (line.contains(root_token)) {
      break;
    }
    line.clear();
  }
  // std::cerr<<inputString.toStdString()<<"\n";
  QXmlStreamReader xml_reader(inputString);
  alCommand* command = nullptr;
  bool document_end = false;
  bool element_is_in_progress = false;
  QString first_elem;
  while (!xml_reader.atEnd() && !document_end && !xml_reader.hasError()) {
    QXmlStreamReader::TokenType token = xml_reader.readNext();
    switch (token) {
      break;
      case QXmlStreamReader::StartElement: {
        const QString xml_name = xml_reader.name().toString();
        // remember the root element
        if (first_elem.isEmpty()) {
          first_elem = xml_name;
        }
        if (xml_name == QStringLiteral("command")) {
          command = new alCommand;
          command->attrs_ = xml_reader.attributes();
          element_is_in_progress = true;
        } else if (xml_name == QStringLiteral("auth-answer")) {
          result.attrs_ = xml_reader.attributes();
          element_is_in_progress = true;
        }
      } break;
      case QXmlStreamReader::Characters: {
        if (!xml_reader.isWhitespace() && command != nullptr &&
            element_is_in_progress) {
          command->value_ = xml_reader.text().toString();
        }
      } break;
      case QXmlStreamReader::EndElement: {
        const QString xml_name = xml_reader.name().toString();
        if (xml_name == QStringLiteral("command") && command != nullptr) {
          result.commands_.append(command);
          command = nullptr;
          element_is_in_progress = false;
        }
        if (xml_name == first_elem) {
          document_end = true;
          element_is_in_progress = false;
        }
      } break;
      case QXmlStreamReader::EndDocument:
        document_end = true;
        element_is_in_progress = false;
        break;
      default:
        break;
    }
  }
  if (xml_reader.hasError()) {
    qDebug() << "XML Error:" << xml_reader.errorString();
  }
  // DebugPrint(result);
  return result;
}

#if 0
int main()
{
	  QXmlSimpleReader reader;
	  alHandler handler;
	  alInputSource source;
	  reader.setContentHandler(&handler);
	  reader.parse(&source);

	  std::cerr<<"number of commands:"<<handler.request_->attrs_.count()<<std::endl;
}

#endif
