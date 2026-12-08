#include "Spravca_autoservisu.h"
#include "Osobny.h"
#include "Uzitkovy.h"
#include <QDebug>
#include <QFile>
#include <QTextStream>
#include <QStringList>
#include <QFileDialog>
#include <qmessagebox.h>


Spravca_autoservisu::Spravca_autoservisu(QWidget *parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);
}

Spravca_autoservisu::~Spravca_autoservisu()
{}


void Spravca_autoservisu::FillTable(QVector<Auto*> auta)
{
    ui.tableWidget->setRowCount(0);
    ui.tableWidget->setRowCount(auta.size());

    int size_rows = auta.size();
    for (int i = 0; i < size_rows; i++)
    {
        QString typ = auta[i]->typ_auto();
        QString marka = QString::fromStdString(auta[i]->Get_znacka());
        QString model = QString::fromStdString(auta[i]->Get_model());
        QString rok = QString::number(auta[i]->Get_rok());
        QString km_firma = auta[i]->km_or_firma();      // virtualna funkcia
        QString servis = auta[i]->Get_servis() ? "Ano" : "Nie";

        ui.tableWidget->setItem(i, 0, new QTableWidgetItem(typ));
        ui.tableWidget->setItem(i, 1, new QTableWidgetItem(marka));
        ui.tableWidget->setItem(i, 2, new QTableWidgetItem(model));
        ui.tableWidget->setItem(i, 3, new QTableWidgetItem(rok));
        ui.tableWidget->setItem(i, 4, new QTableWidgetItem(km_firma));
        ui.tableWidget->setItem(i, 5, new QTableWidgetItem(servis));
    }
}


void Spravca_autoservisu::on_actionLoad_triggered()
{
    QString cesta = QFileDialog::getOpenFileName(this, "Otvorit subor", "", "CSV (*.csv)");

    if (cesta.isEmpty())
    {
        return;
    }

    if (!manager.LoadFILE(cesta))
    {
        QMessageBox::warning(this, "Error", "Subor sa nepodarilo otvorit.");
        return;
    }

    ui.SelectAutoComboBox->setCurrentIndex(0);
    FillTable(manager.Vsetky());
}


void Spravca_autoservisu::on_actionSave_triggered()
{
    QString cesta = QFileDialog::getSaveFileName(this, "Ulozit subor", "", "CSV (*.csv)");

    if (cesta.isEmpty())
    {
        return;
    }

    if (!manager.SaveFILE(cesta))
    {
        QMessageBox::warning(this, "Error", "Subor sa nepodarilo ulozit.");
        return;
    }
}


void  Spravca_autoservisu::on_ApplyFilter_clicked()
{
    switch (ui.SelectAutoComboBox->currentIndex())
    {
    case 0:
        FillTable(manager.Vsetky());
        break;

    case 1:
        FillTable(manager.PodlaStavu(true));
        break;
       
    case 2:
        FillTable(manager.PodlaStavu(false));
        break;

    case 3:
        {
            QVector<Auto*> auta_u;
            int size_u = manager.Vsetky_Uzitkovy().size();

            for (int i = 0; i < size_u; i++)
            {
                auta_u.append(manager.Vsetky_Uzitkovy()[i]);
            }
            FillTable(auta_u);
            break;
        }

    case 4:
        {
            QVector<Auto*> auta_o;
            int size_o = manager.Vsetky_Osobny().size();

            for (int i = 0; i < size_o; i++)
            {
                auta_o.append(manager.Vsetky_Osobny()[i]);
            }
            FillTable(auta_o);
            break;
        }
    }
}


void  Spravca_autoservisu::on_DeclineFilter_clicked()
{
    ui.SelectAutoComboBox->setCurrentIndex(0);
    FillTable(manager.Vsetky());
}


void  Spravca_autoservisu::on_ChangeStatus_clicked()
{
    int current_row = ui.tableWidget->currentRow();
    if (current_row < 0)
    {
        QMessageBox::warning(this, "Error", "Nie je vybrany riadok.");
        return;
    }

    Auto* selected = manager.Vsetky()[current_row];

    if (selected->Get_servis() == true)
    {
        selected->Set_servis(false);
    }
    else {
        selected->Set_servis(true);
    }

    on_ApplyFilter_clicked();
}


void Spravca_autoservisu::on_DeleteRow_clicked()
{
    int current_row = ui.tableWidget->currentRow();
    if (current_row < 0)
    {
        QMessageBox::warning(this, "Error", "Nie je vybrany riadok.");
        return;
    }

    Auto* selected = manager.Vsetky()[current_row];
    manager.DeleteAuto(selected);
    FillTable(manager.Vsetky());
}