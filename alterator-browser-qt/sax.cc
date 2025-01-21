#include "sax.hh"

#include <QTextStream>
#include <QXmlStreamReader>
#include <QtDebug>
#include <cstdint>
#include <iostream>
#include <memory>
#include <stack>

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

bool collateTags (const QString& line, std::stack<QString>& stack){
  if (line.isEmpty()){
    return false;
  } 
  const QChar opening_bracket=QStringLiteral("<").front();
  const QChar space_symbol=QStringLiteral(" ").front();
  const QChar closing_bracket=QStringLiteral(">").front();
  const QChar slash_symbol=QStringLiteral("/").front();
  constexpr uint8_t kMaxIterations=100;
  int glob_pos=0;
  int it_counter=0;
  const int length=line.length();
  while (glob_pos<length && it_counter<kMaxIterations){   
    int pos_start = line.indexOf(opening_bracket,glob_pos);
    if (pos_start < glob_pos){ 
      return false;
    }    
    int pos_end = line.indexOf(space_symbol,pos_start);
    if (pos_end==-1){
      pos_end = line.indexOf(closing_bracket,pos_start);
    }
    if (pos_end <= pos_start){     
      return false;
    }
    ++pos_start;
    const QString curr_tag=line.mid(pos_start,pos_end-pos_start);
    if (curr_tag.isEmpty()){
      glob_pos=pos_end+1;
      ++it_counter;
      continue;
    }    
    const bool is_closing_tag=curr_tag.front() == slash_symbol;
    if (!stack.empty()  &&  
        is_closing_tag &&
        stack.top()==curr_tag.mid(1,curr_tag.length()-1)){
          stack.pop();          
    }
    else {
      stack.push(curr_tag);
      //std::cerr<< "found opening tag "<<curr_tag.toStdString()<<"\n";
    }
    ++it_counter;
    glob_pos=pos_end+1;    
    //std::cerr <<"Stack size ="<<stack.size()<<"\n";
  } 
  return true;  
}

alRequest readRequest() {
  alRequest result;
  QTextStream cinStream(stdin);
  QString inputString;
  inputString.reserve(1000);
  QString line;
  std::stack<QString> xml_stack;

  while (cinStream.readLineInto(&line) /* && !line.isEmpty() */ ) {
    line = line.trimmed();
    inputString.append(line);
    inputString.append(QLatin1Char('\n'));
    //std::cerr <<line.toStdString()<<"\n";
    collateTags(line,xml_stack);
    if (xml_stack.empty()){
      //std::cerr<<"message closed\n";
      break;
    }  
    line.clear();
  }
  // std::cerr<<inputString.toStdString()<<"\n";
  QXmlStreamReader xml_reader(inputString);
  std::unique_ptr<alCommand> command;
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
          command = std::make_unique<alCommand>();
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
          result.commands_.append(command.release());
          command.reset();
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
