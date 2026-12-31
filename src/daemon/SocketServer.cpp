/***************************************************************************
* Copyright (c) 2015 Pier Luigi Fiorini <pierluigi.fiorini@gmail.com>
* Copyright (c) 2013 Abdurrahman AVCI <abdurrahmanavci@gmail.com>
*
* This program is free software; you can redistribute it and/or modify
* it under the terms of the GNU General Public License as published by
* the Free Software Foundation; either version 2 of the License, or
* (at your option) any later version.
*
* This program is distributed in the hope that it will be useful,
* but WITHOUT ANY WARRANTY; without even the implied warranty of
* MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
* GNU General Public License for more details.
*
* You should have received a copy of the GNU General Public License
* along with this program; if not, write to the
* Free Software Foundation, Inc.,
* 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.
***************************************************************************/

#include "SocketServer.h"

#include "Configuration.h"
#include "Constants.h"
#include "DaemonApp.h"
#include "Messages.h"
#include "PowerManager.h"
#include "SocketWriter.h"

#include <QDir>
#include <QFile>
#include <QLocalServer>
#include <QTemporaryDir>

namespace SDDM {
    SocketServer::SocketServer(QObject *parent) : QObject(parent) {
    }

    SocketServer::~SocketServer() {
        stop();
    }

    QString SocketServer::socketAddress() const {
        if (m_server)
            return m_server->fullServerName();
        return QString();
    }

    bool SocketServer::start() {
        if (m_server)
            return false;

        // Reserve a directory atomically so independent displays cannot
        // publish or remove each other's socket paths.
        const QDir runtimeDir = daemonApp->testing()
            ? QDir::temp()
            : QDir(QStringLiteral(RUNTIME_DIR));
        if (!daemonApp->testing() && !QDir().mkpath(runtimeDir.absolutePath())) {
            qWarning() << "Failed to create GXDM runtime directory" << runtimeDir.absolutePath();
            return false;
        }
        auto socketDir = std::make_unique<QTemporaryDir>(
            runtimeDir.filePath(QStringLiteral("gxdm-XXXXXX")));
        if (!socketDir->isValid()) {
            qWarning() << "Failed to create greeter socket directory:" << socketDir->errorString();
            return false;
        }

        auto server = std::make_unique<QLocalServer>(this);
        server->setSocketOptions(QLocalServer::UserAccessOption);
        if (!server->listen(socketDir->filePath(QStringLiteral("greeter")))) {
            qWarning() << "Failed to listen on greeter socket:" << server->errorString();
            return false;
        }

        // Let the greeter traverse the directory. The socket itself still
        // requires the owning user, which Display sets before launching it.
        if (!QFile::setPermissions(socketDir->path(), QFile::ReadOwner | QFile::WriteOwner
                | QFile::ExeOwner | QFile::ExeGroup | QFile::ExeOther)) {
            qWarning() << "Failed to set permissions on greeter socket directory";
            return false;
        }

        m_socketDir = std::move(socketDir);
        m_server = server.release();
        connect(m_server, &QLocalServer::newConnection, this, &SocketServer::newConnection);
        qDebug() << "Socket server started." << m_server->fullServerName();
        return true;
    }

    void SocketServer::stop() {
        if (!m_server)
            return;

        // Close the listener now, but defer deleting its client sockets in
        // case a stop was triggered while handling a greeter message.
        m_server->close();
        m_server->deleteLater();
        m_server = nullptr;
        m_socketDir.reset();
        qDebug() << "Socket server stopped.";
    }

    void SocketServer::newConnection() {
        // get pending connection
        QLocalSocket *socket = m_server->nextPendingConnection();

        // connect signals
        connect(socket, &QLocalSocket::readyRead, this, &SocketServer::readyRead);
        connect(socket, &QLocalSocket::disconnected, socket, &QLocalSocket::deleteLater);
    }

    void SocketServer::readyRead() {
        QLocalSocket *socket = qobject_cast<QLocalSocket *>(sender());

        // check socket
        if (!socket)
            return;

        // input stream
        QDataStream input(socket);

        // Qt's QLocalSocket::readyRead is not designed to be called at every socket.write(), 
        // so we need to use a loop to read all the signals.
        while(socket->bytesAvailable()) {
            // read message
            quint32 message;
            input >> message;

            switch (GreeterMessages(message)) {
                case GreeterMessages::Connect: {
                    // log message
                    qDebug() << "Message received from greeter: Connect";

                    // send capabilities
                    SocketWriter(socket) << quint32(DaemonMessages::Capabilities) << quint32(daemonApp->powerManager()->capabilities());

                    // send host name
                    SocketWriter(socket) << quint32(DaemonMessages::HostName) << daemonApp->hostName();

                    // send last session
                    const QString lastSession = mainConfig.Users
                        .RememberLastSession.get()
                            ? stateConfig.Last.Session.get()
                            : QString();
                    SocketWriter(socket) << quint32(DaemonMessages::LastSession) << lastSession;

                    // emit signal
                    emit connected();
                }
                break;
                case GreeterMessages::Login: {
                    // log message
                    qDebug() << "Message received from greeter: Login";

                    // read username, pasword etc.
                    QString user, password, filename;
                    Session session;
                    input >> user >> password >> session;

                    // emit signal
                    emit login(socket, user, password, session);
                }
                break;
                case GreeterMessages::FingerprintProbe: {
                    QString user;
                    input >> user;
                    emit fingerprintProbe(socket, user);
                }
                break;
                case GreeterMessages::FingerprintLogin: {
                    qDebug() << "Message received from greeter: FingerprintLogin";
                    QString user;
                    Session session;
                    input >> user >> session;
                    emit fingerprintLogin(socket, user, session);
                }
                break;
                case GreeterMessages::FingerprintCancel:
                    emit fingerprintCancel(socket);
                    break;
                case GreeterMessages::EnableTransitions:
                    socket->setProperty("transitions", true);
                    break;
                case GreeterMessages::TransitionReady:
                    emit transitionReady(socket);
                    break;
                case GreeterMessages::PowerOff: {
                    // log message
                    qDebug() << "Message received from greeter: PowerOff";

                    // power off
                    daemonApp->powerManager()->powerOff();
                }
                break;
                case GreeterMessages::Reboot: {
                    // log message
                    qDebug() << "Message received from greeter: Reboot";

                    // reboot
                    daemonApp->powerManager()->reboot();
                }
                break;
                case GreeterMessages::Suspend: {
                    // log message
                    qDebug() << "Message received from greeter: Suspend";

                    // suspend
                    daemonApp->powerManager()->suspend();
                }
                break;
                case GreeterMessages::Hibernate: {
                    // log message
                    qDebug() << "Message received from greeter: Hibernate";

                    // hibernate
                    daemonApp->powerManager()->hibernate();
                }
                break;
                case GreeterMessages::HybridSleep: {
                    // log message
                    qDebug() << "Message received from greeter: HybridSleep";
                    // hybrid sleep
                    daemonApp->powerManager()->hybridSleep();
                }
                break;
                default: {
                    // log message
                    qWarning() << "Unknown message" << message;
                }
            }
        }

    }

    bool SocketServer::prepareTransition(QLocalSocket *socket, bool preserveBackground) {
        if (!socket || !socket->property("transitions").toBool()) {
            return false;
        }

        const auto message = preserveBackground
            ? DaemonMessages::PreserveBackground
            : DaemonMessages::FadeToBlack;

        SocketWriter(socket) << quint32(message);
        return true;
    }

    void SocketServer::loginFailed(QLocalSocket *socket) {
        SocketWriter(socket) << quint32(DaemonMessages::LoginFailed);
    }

    void SocketServer::loginSucceeded(QLocalSocket *socket) {
        SocketWriter(socket) << quint32(DaemonMessages::LoginSucceeded);
    }

    void SocketServer::informationMessage(QLocalSocket *socket, const QString &message) {
        SocketWriter(socket) << quint32(DaemonMessages::InformationMessage) << message;
    }

    void SocketServer::fingerprintAvailable(QLocalSocket *socket, const QString &user, bool available) {
        SocketWriter(socket) << quint32(DaemonMessages::FingerprintAvailable) << user << quint32(available ? 1 : 0);
    }

    void SocketServer::fingerprintRejected(QLocalSocket *socket, const QString &message) {
        SocketWriter(socket) << quint32(DaemonMessages::FingerprintRejected) << message;
    }

    void SocketServer::fingerprintFinished(QLocalSocket *socket) {
        SocketWriter(socket) << quint32(DaemonMessages::FingerprintFinished);
    }
}
