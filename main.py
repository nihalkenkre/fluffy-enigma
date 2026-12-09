from PySide6.QtWidgets import QApplication, QMainWindow
from PySide6.QtGui import QWindow, QSurface

import sys
import vulkan

class Viewport(QWindow):
    def __init__(self):
        super().__init__()


class MainWindow(QMainWindow):
    def __init__(self):
        super().__init__()

        self.setWindowTitle("Fluffy Enigma")
        self.setBaseSize(1280, 720)


if __name__ == '__main__':
    app = QApplication(sys.argv)
    mainwindow = MainWindow()
    print('MW', mainwindow.winId())
    mainwindow.show()

    viewport = Viewport()
    print('V', viewport.winId())
    viewport.show()

    vulkan.init()
    vulkan.shutdown()

    app.exec()
