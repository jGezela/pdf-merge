#include "PdfMerge.h"

PdfMerge::PdfMerge(QWidget *parent): QMainWindow(parent) {
	ui.setupUi(this);

	QSettings settings("PdfMerge", "Settings");
	this->defaultPath = QStandardPaths::writableLocation(QStandardPaths::DesktopLocation);
	this->lastDir = settings.value("lastDirectory", defaultPath).toString();

	this->filenames = QStringList();

	ui.filesListWidget->setDragEnabled(true);
	ui.filesListWidget->setAcceptDrops(true);
	ui.filesListWidget->setDragDropMode(QAbstractItemView::InternalMove);
	ui.filesListWidget->setSelectionMode(QAbstractItemView::SingleSelection);
	ui.filesListWidget->setContextMenuPolicy(Qt::CustomContextMenu);

	connect(ui.filesListWidget, &QListWidget::customContextMenuRequested, this, &PdfMerge::showFileContextMenu);
	connect(ui.addFilesBtn, &QPushButton::clicked, this, &PdfMerge::onAddFilesBtnClick);
	connect(ui.clearFilesBtn, &QPushButton::clicked, this, &PdfMerge::onClearFilesBtnClick);
	connect(ui.mergeFilesBtn, &QPushButton::clicked, this, &PdfMerge::onMergeFilesBtnClick);
}

PdfMerge::~PdfMerge() {}

void PdfMerge::onAddFilesBtnClick() {
	QSettings settings("PdfMerge", "Settings");

	QStringList selectedFilenames;
	selectedFilenames = QFileDialog::getOpenFileNames(this, "Wybierz pliki PDF", lastDir, "Pliki PDF (*.pdf)");
	filenames.append(selectedFilenames);

	if(!selectedFilenames.isEmpty()) {
		QString lastDir = QFileInfo(selectedFilenames.last()).absolutePath();
		settings.setValue("lastDirectory", lastDir);

		ui.filesListWidget->addItems(selectedFilenames);
	}
}

void PdfMerge::onClearFilesBtnClick() {
	ui.filesListWidget->clear();
	filenames.clear();
}

void PdfMerge::onMergeFilesBtnClick() {
	if (filenames.size() < 2) {
		QMessageBox::warning(this, "Ostrzeżenie", "Musisz wybrać co najmniej 2 pliki PDF do połączenia.");
		return;
	}

	QString savePath = QFileDialog::getSaveFileName(this, "Zapisz połączony plik PDF", lastDir + "/Połączony.pdf", "Plik PDF (*.pdf)");

	if (!savePath.isEmpty()) {
		updateFilesFromList();
		mergePdfsFiels(savePath);
	}
}

void PdfMerge::showFileContextMenu(const QPoint& pos) {
	QListWidgetItem* item = ui.filesListWidget->itemAt(pos);
	if (!item) return;

	QMenu contextMenu(this);
	QAction *deleteAction = contextMenu.addAction("Usuń plik");
	deleteAction->setIcon(QIcon::fromTheme("edit-delete"));

	QAction* selectedAction = contextMenu.exec(ui.filesListWidget->viewport()->mapToGlobal(pos));
	if (selectedAction == deleteAction) {
		delete ui.filesListWidget->takeItem(ui.filesListWidget->row(item));
		updateFilesFromList();
	}
}

void PdfMerge::mergePdfsFiels(QString savePath) {
	QString qpdfPath = QCoreApplication::applicationDirPath() + "/qpdf/qpdf.exe";

	QStringList arguments;
	arguments << filenames.first();
	arguments << "--pages";
	for (const QString& file : filenames) {
		arguments << file;
	}
	arguments << "--" << savePath;
	QProcess qpdfProcess;
	qpdfProcess.start(qpdfPath, arguments);

	if (!qpdfProcess.waitForFinished()) {
		QMessageBox::critical(this, "Błąd", "Nie udało się uruchomić qpdf.exe");
		return;
	}

	if (qpdfProcess.exitCode() == 0) {
		QMessageBox::information(this, "Sukces", "Połączony plik PDF został zapisany w wybranej lokalizacji.");
	}
	else {
		QString errorOutput = qpdfProcess.readAllStandardError();
		QMessageBox::critical(this, "Błąd QPDF", "Wystąpił błąd podczas łączenia plików PDF:\n" + errorOutput);
	}
}

void PdfMerge::updateFilesFromList() {
	filenames.clear();
	for (int i=0; i<ui.filesListWidget->count(); i++) {
		filenames.append(ui.filesListWidget->item(i)->text());
	}
}