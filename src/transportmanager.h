/*
    SPDX-FileCopyrightText: 2006-2007 Volker Krause <vkrause@kde.org>

    SPDX-License-Identifier: LGPL-2.0-or-later
*/

#pragma once

#include "mailtransport_export.h"
#include "transport.h"
#include "transporttype.h"

#include <QList>
#include <QObject>

#include <memory>

class QWidget;

namespace MailTransport
{
class Transport;
class TransportJob;
class TransportManagerPrivate;

/*!
  \qmltype TransportManager
  \inqmlmodule org.kde.mailtransport
  \nativetype MailTransport::TransportManager
  \brief Provides access to configured mail transports.
*/
/*!
  \class MailTransport::TransportManager
  \inmodule KMailTransport
  \inheaderfile MailTransport/TransportManager
  \brief Central transport management interface.

  This class manages the creation, configuration, and removal of mail
  transports, as well as the loading and storing of mail transport settings.

  It also handles the creation of transport jobs, although that behaviour is
  deprecated and you are encouraged to use \c Akonadi::MessageQueueJob from akonadi-mime.
*/
class MAILTRANSPORT_EXPORT TransportManager : public QObject
{
    Q_OBJECT
    Q_CLASSINFO("D-Bus Interface", "org.kde.pim.TransportManager")

    friend class Transport;
    friend class TransportManagerPrivate;

public:
    /*!
      Destructor.
    */
    ~TransportManager() override;

    /*!
      Returns the TransportManager instance.
    */
    static TransportManager *self();

    /*!
      Tries to load passwords asynchronously from KWallet if needed.
      The passwordsChanged() signal is emitted once the passwords have been loaded.
      Nothing happens if the passwords were already available.
    */
    Q_INVOKABLE void loadPasswordsAsync();

    /*!
      Returns the Transport object with the given id.
      \a id The identifier of the Transport.
      \a def if set to true, the default transport will be returned if the
      specified Transport object could not be found, 0 otherwise.
      Returns A Transport object for immediate use. It might become invalid as
      soon as the event loop is entered again due to remote changes. If you need
      to store a Transport object, store the transport identifier instead.
    */
    Q_INVOKABLE Transport *transportById(Transport::Id id, bool def = true) const;

    /*!
      Returns the transport object with the given name.
      \a name The transport name.
      \a def if set to true, the default transport will be returned if the
      specified Transport object could not be found, 0 otherwise.
      Returns A Transport object for immediate use, see transportById() for
      limitations.
    */
    Q_INVOKABLE Transport *transportByName(const QString &name, bool def = true) const;

    /*!
      Returns a list of all available transports.
      Note The Transport objects become invalid as soon as a change occur, so
      they are only suitable for immediate use.
    */
    Q_INVOKABLE [[nodiscard]] QList<Transport *> transports() const;

    /*!
      Returns a list of all available transport types.
    */
    Q_INVOKABLE [[nodiscard]] QList<TransportType> types() const;

    /*!
      Creates a new, empty Transport object. The object is owned by the caller.
      If you want to add the Transport permanently (eg. after configuring it)
      call addTransport().
    */
    Q_INVOKABLE Transport *createTransport() const;

    /*!
      Adds the given transport. The object ownership is transferred to
      TransportMananger, ie. you must not delete \a transport.
      \a transport The Transport object to add.
    */
    Q_INVOKABLE void addTransport(Transport *transport);

    /*!
      Creates a mail transport job for the given transport identifier.
      Returns 0 if the specified transport is invalid.
      \a transportId The transport identifier.

      \deprecated use MessageQueueJob to queue messages
                  and rely on the Dispatcher Agent to send them.
    */
    MAILTRANSPORT_DEPRECATED TransportJob *createTransportJob(Transport::Id transportId);

    /*!
      Creates a mail transport job for the given transport identifier,
      or transport name.
      Returns 0 if the specified transport is invalid.
      \a transport A string defining a mail transport.

      \deprecated use MessageQueueJob to queue messages
                  and rely on the Dispatcher Agent to send them.
    */
    MAILTRANSPORT_DEPRECATED TransportJob *createTransportJob(const QString &transport);

    /*!
      Executes the given transport job. This is the preferred way to start
      transport jobs. It takes care of asynchronously loading passwords from
      KWallet if necessary.
      \a job The completely configured transport job to execute.

      \deprecated use MessageQueueJob to queue messages
                  and rely on the Dispatcher Agent to send them.
    */
    MAILTRANSPORT_DEPRECATED void schedule(TransportJob *job);

    /// Describes when to show the transport creation dialog
    /*!
     */
    enum ShowCondition {
        Always, ///< Show the transport creation dialog unconditionally
        IfNoTransportExists ///< Only show the transport creation dialog if no transport currently
        ///  exists. Ask the user if he wants to add a transport in
        ///  the other case.
    };

    /*!
      Shows a dialog for creating and configuring a new transport.
      \a parent Parent widget of the dialog.
      \a showCondition the condition under which the dialog is shown at all
      Returns True if a new transport has been created and configured.
      \since 4.4
    */
    bool showTransportCreationDialog(QWidget *parent, ShowCondition showCondition = Always);

    /*!
      Open a configuration dialog for an existing transport.
      \a identifier The identifier.
      \a transport The transport to configure.  It can be a new transport,
                       or one already managed by TransportManager.
      \a parent The parent widget for the dialog.
      Returns True if the user clicked Ok, false if the user cancelled.
      \since 4.4
    */
    bool configureTransport(const QString &identifier, Transport *transport, QWidget *parent);

    /*!
      Initializes a transport using the plugin identified by \a identifier.
    */
    Q_INVOKABLE void initializeTransport(const QString &identifier, Transport *transport);

public:
    /*!
      Returns true if there are no mail transports at all.
    */
    Q_INVOKABLE bool isEmpty() const;

    /*!
      Returns a list of transport identifiers.
    */
    Q_INVOKABLE QList<int> transportIds() const;

    /*!
      Returns a list of transport names.
    */
    Q_INVOKABLE QStringList transportNames() const;

    /*!
      Returns the default transport name.
    */
    Q_INVOKABLE QString defaultTransportName() const;

    /*!
      Returns the default transport identifier.
      Invalid if there are no transports at all.
    */
    Q_INVOKABLE int defaultTransportId() const;

    /*!
      Sets the default transport. The change will be in effect immediately.
      \a id The identifier of the new default transport.
    */
    Q_INVOKABLE void setDefaultTransport(int id);

    /*!
      Deletes the specified transport.
      \a id The identifier of the mail transport to remove.
    */
    Q_INVOKABLE void removeTransport(int id);

    /*!
     */
    void removePasswordFromWallet(Transport::Id id);
Q_SIGNALS:
    /*!
      Emitted when transport settings have changed (by this or any other
      TransportManager instance).
    */
    Q_SCRIPTABLE void transportsChanged();

    /*!
      Internal signal to synchronize all TransportManager instances.
      This signal is emitted by the instance writing the changes.
      You probably want to use transportsChanged() instead.
    */
    Q_SCRIPTABLE void changesCommitted();

    /*!
      Emitted when passwords have been loaded from the wallet.
      If you made a deep copy of a transport, you should call updatePasswordState()
      for the cloned transport to ensure its password is updated as well.
    */
    void passwordsChanged();

    /*!
      Emitted when a transport is deleted.
      \a id The identifier of the deleted transport.
      \a name The name of the deleted transport.
    */
    void transportRemoved(int id, const QString &name);

    /*!
      Emitted when a transport has been renamed.
      \a id The identifier of the renamed transport.
      \a oldName The old name.
      \a newName The new name.
    */
    void transportRenamed(int id, const QString &oldName, const QString &newName);

protected:
    /*!
      Loads all passwords synchronously.
    */
    void loadPasswords();

    /*!
      Singleton class, the only instance resides in the static object sSelf.
    */
    TransportManager();

private:
    // These are used by our friend, Transport
    void emitChangesCommitted();
    void updatePluginList();

private:
    std::unique_ptr<TransportManagerPrivate> const d;

    Q_PRIVATE_SLOT(d, void slotTransportsChanged())
};
} // namespace MailTransport
