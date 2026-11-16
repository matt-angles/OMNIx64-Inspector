#include "CoffInspector.hpp"

#include "widget/PropListWidget.hpp"
#include "widget/ObjListWidget.hpp"
#include "widget/QHexView/qhexview.h"
#include "widget/QHexView/model/qhexdocument.h"
#include "widget/QHexView/model/buffer/qmemoryrefbuffer.h"
#include "widget/QHexView/model/qhexoptions.h"
#include <QHBoxLayout>
#include <QListWidget>
#include <QStackedWidget>
#include <QDateTime>
#include <QTableWidget>


CoffInspector::CoffInspector(std::ifstream& coffFile)
    : coff()
{
    coff = coff_parse(coffFile);

    auto lyt = new QHBoxLayout(this);
    auto l = new QListWidget();
    auto s = new QStackedWidget();
    lyt->addWidget(l);
    lyt->addWidget(s);

    auto sHeader = new PropListWidget();
    sHeader->add_hex("File signature", coff->header.sig, 4);
    sHeader->add_int("Number of sections", coff->header.sectionCount);
    if (coff->header.timestamp == 0)
        sHeader->add_str("Timestamp", "0");
    else
        sHeader->add_str("Timestamp", QDateTime::fromSecsSinceEpoch(coff->header.timestamp).toString());
    sHeader->add_hex("Symbol table offset", coff->header.symAddr, 8);
    sHeader->add_int("Number of symbols", coff->header.symCount);
    sHeader->add_size("Size of system data", coff->header.sysDataSize);
    sHeader->add_str("Flags", QString::fromStdString(headerFlags_to_str(coff->header.flags)));
    sHeader->resizeColumnToContents(0);
    l->addItem("Header");
    s->addWidget(sHeader);

    if (coff->sysData != nullptr)
    {
        auto sSysModel = QHexDocument::fromMemory<QMemoryRefBuffer>(reinterpret_cast<char*>(coff->sysData), coff->header.sysDataSize);
        auto sSys = new QHexView();
        sSys->setDocument(sSysModel);
        sSys->setOptions(QHexOptions::omniSmall);
        l->addItem("System Data");
        s->addWidget(sSys);
    }

    for (int i=0; i < coff->header.sectionCount; i++)
    {
        auto& entry = coff->sectionTable[i];

        auto sSecEntry = new PropListWidget();
        sSecEntry->add_str("Section name", entry.name);
        sSecEntry->add_hex("Physical address", entry.realPtr, 8);
        sSecEntry->add_hex("Logical address", entry.virtPtr, 8);
        sSecEntry->add_size("Size", entry.size);
        sSecEntry->add_hex("Offset", entry.addr, 8);
        sSecEntry->add_hex("Relocations offset", entry.relocAddr, 8);
        sSecEntry->add_hex("Line numbers offset", entry.linesAddr, 8);
        sSecEntry->add_int("Number of relocations", entry.relocCount);
        sSecEntry->add_int("Number of line numbers", entry.linesCount);
        sSecEntry->add_str("Flags", QString::fromStdString(sectionFlags_to_str(entry.flags)));
        sSecEntry->resizeColumnToContents(0);
        l->addItem(entry.name);
        s->addWidget(sSecEntry);

        auto& section = coff->sections[i];
        if (section.data != nullptr)
        {
            auto sSecModel = QHexDocument::fromMemory<QMemoryRefBuffer>(reinterpret_cast<char*>(section.data), entry.size);
            auto sSec = new QHexView();
            sSec->setDocument(sSecModel);
            sSec->setOptions(QHexOptions::omniSmall);
            l->addItem("Raw Data");
            s->addWidget(sSec);
        }
        if (section.relocs != nullptr)
        {
            auto sSecRel = new QTableWidget(entry.relocCount, 3);
            sSecRel->setHorizontalHeaderLabels({"Address", "Symbol", "Type"});
            for (int j=0; j < entry.relocCount; j++)
            {
                auto reloc = section.relocs[j];
                sSecRel->setItem(j, 0, new QTableWidgetItem(QString("0x%1").arg(reloc.virtPtr, 8, 16, '0')));
                sSecRel->setItem(j, 1, new QTableWidgetItem(QString("0x%1").arg(reloc.sym, 8, 16, '0')));
                sSecRel->setItem(j, 2, new QTableWidgetItem(QString::fromStdString(relocType_to_str(reloc.type))));
            }
            l->addItem("Relocations");
            s->addWidget(sSecRel);
        }
    }

    auto sSym = new ObjListWidget();
    for (int i=0; i < coff->header.symCount; i++)
    {
        auto& sym = coff->syms[i];

        auto sSymEntry = new PropListWidget();
        sSymEntry->add_str("Symbol name", sym.name);
        sSymEntry->add_hex("Value", sym.value, 8);  // TODO: parse value
        sSymEntry->add_int("Section number", sym.sectionNum);   // TODO: parse name
        sSymEntry->add_hex("Type", sym.type, 4);    // TODO: parse type
        sSymEntry->add_str("Class", QString::fromStdString(symbolClass_to_str(sym.cls)));
        sSymEntry->add_int("Number of auxiliary symbols", sym.auxCount);
        for (int j=0; j < sym.auxCount; i++,j++)
        {
            Coff_Symbol* unkSym = coff->syms+i;
            switch (sym.cls)
            {
                default:
                    sSymEntry->add_bytes("Unknown data (padded)", reinterpret_cast<char*>(&unkSym), sizeof(unkSym));
            }
        }
        sSym->add_obj(coff_get_str(*coff, sym.name), sSymEntry);
    }
    l->addItem("Symbol Table");
    s->addWidget(sSym);

    auto sStrTable = new QListWidget();
    int i=0;
    sStrTable->addItem(coff->strTable);
    while (i < coff->strTableSize-1)
    {
        if (coff->strTable[i++] == '\0')
            sStrTable->addItem(coff->strTable+i);
    }
    l->addItem("String Table");
    s->addWidget(sStrTable);

    connect(l, &QListWidget::currentRowChanged,
            s, &QStackedWidget::setCurrentIndex);
}

CoffInspector::~CoffInspector()
{
    coff_destroy(coff);
}
