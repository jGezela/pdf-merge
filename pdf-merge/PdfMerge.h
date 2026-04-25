#pragma once

#include <QtWidgets/QMainWindow>
#include <QStandardPaths>
#include <QMessageBox>
#include <QFileDialog>
#include <QSettings>
#include <QProcess>
#include <QMenu>

#include "ui_PdfMerge.h"

class PdfMerge : public QMainWindow {
    Q_OBJECT

public:
    PdfMerge(QWidget *parent = nullptr);
    ~PdfMerge();

private:
    Ui::PdfMergeClass ui;

	QString defaultPath;
	QString lastDir;

    QStringList filenames;

    void onAddFilesBtnClick();
	void onClearFilesBtnClick();
	void onMergeFilesBtnClick();

	void showFileContextMenu(const QPoint& pos);
	void updateFilesFromList();
    void mergePdfsFiels(QString savePath);
};
