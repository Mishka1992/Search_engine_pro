#include "invertedindex.h"

QMutex mtx;
Entry InvertedIndex::IndexFile(const QString& content,size_t index,const QString& word)
{
    mtx.lock();
    QRegularExpression reg("\\s+");
    Entry entry;

    entry.doc_id=index;
    entry.count=0;
    QStringList text=content.split(reg);
    for (int index = 0; index < text.length(); index++)
    {
        if(text.at(index)==word)
        {
            entry.count++;
        }
    }

    mtx.unlock();
    return entry;
}



void InvertedIndex::UpdateDocumentBase(QVector<QString> input_docs)
{

    if(input_docs.empty())
    {
        return;
    }

    for(auto &i: input_docs)
    {
        docs.push_back(i);
    }

}

QVector<Entry> InvertedIndex::GetWordCount(const QString &word)
{
    QVector<Entry> entry;
    if(docs.empty())
    {
        return {};
    }

    for(int i=0;i<docs.size();i++)
    {
        QFuture<Entry> entFind=QtConcurrent::run(&InvertedIndex::IndexFile,this,docs[i],i,word);
        Entry entrRes=entFind.result();
        if(entrRes.count!=0)
        {
            entry.push_back(entrRes);
        }
    }
    freq_dictionary.insert(freq_dictionary.key(entry),freq_dictionary.value(word)); // íå çíàþ çà÷åì map
    return entry;
}
