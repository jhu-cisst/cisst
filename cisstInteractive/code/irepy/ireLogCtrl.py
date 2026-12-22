# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author(s): Peter Kazanzides
# Created on: 2004-04-30
#
# Copyright (c) 2004-2026 Johns Hopkins University

#  The ireLogCtrl class defines the panel used for the logger.
#  Currently, it contains a header and a text control (wx.TextCtrl)
#  for the log output.  The header includes a checkbox to enable/disable
#  the logger and a Choice selector to allow the user to change the
#  sink log level (cmnLogLevel).
#
#  Currently, if the IRE is not embedded (i.e., not called from a
#  C++ program), the logger functionality is disabled because the
#  ireLogger module is not available.


""" ireLogCtrl

"""

from cisstCommonPython import cmnLog, cmnLogLevel

import wx
import wx.lib.newevent

# This creates a new Event class and a EVT binder function
(UpdateLogEvent, EVT_UPDATE_LOG) = wx.lib.newevent.NewEvent()

# See if the IRE is embedded in a C++ application.
# This can be determined by checking whether the ireLogger
# module can be imported, because ireLogger is created
# by the cisstInteractive (C++) library.
ireEmbedded = True
try:
    import ireLogger
except ImportError:
    ireEmbedded = False


class ireLogCtrl(wx.Panel):

    _LOG_LEVELS = [
        ('trace', cmnLogLevel.trace),
        ('debug', cmnLogLevel.debug),
        ('info', cmnLogLevel.info),
        ('warn', cmnLogLevel.warn),
        ('error', cmnLogLevel.err),
        ('critical', cmnLogLevel.critical),
        ('off', cmnLogLevel.off),
    ]

    def __init__(self, parent, id, title='',
                 style=wx.TE_READONLY | wx.HSCROLL | wx.TE_MULTILINE | wx.TE_RICH):
        wx.Panel.__init__(self, parent, id)

        self.SetBackgroundColour(wx.BLUE)

        Font = wx.Font(10, wx.FONTFAMILY_ROMAN, wx.FONTSTYLE_NORMAL, wx.FONTWEIGHT_NORMAL)
        self.Text = wx.StaticText(self, -1, title, style=wx.ALIGN_LEFT)
        self.Text.SetForegroundColour(wx.WHITE)
        self.Text.SetFont(Font)
        self.EnableBox = wx.CheckBox(self, -1, 'Enabled')
        self.EnableBox.SetForegroundColour(wx.WHITE)
        self.EnableBox.SetFont(Font)
        self.LogLevelText = wx.StaticText(self, -1, 'Log Level: ')
        self.LogLevelText.SetForegroundColour(wx.WHITE)
        self.LogLevelText.SetFont(Font)

        self.Bind(EVT_UPDATE_LOG, self.OnUpdateLog)

        level_value = int(cmnLog.GetLevel())
        if ireEmbedded:
            level_value = ireLogger.GetLevel()

        self.LogLevelChoice = wx.Choice(
            self, -1, choices=[name for name, _ in self._LOG_LEVELS]
        )
        selected_index = 0
        for idx, (_, enum_val) in enumerate(self._LOG_LEVELS):
            if int(enum_val) == int(level_value):
                selected_index = idx
                break
        self.LogLevelChoice.SetSelection(selected_index)

        if not ireEmbedded:
            self.EnableBox.Enable(False)
            self.LogLevelText.Enable(False)
            self.LogLevelChoice.Enable(False)

        self.HeaderSizer = wx.BoxSizer(wx.HORIZONTAL)
        self.HeaderSizer.Add(self.Text, 0, wx.ALIGN_TOP)
        self.HeaderSizer.Add((0, 0), 3)   # Add a stretchable space
        self.HeaderSizer.Add(self.EnableBox, 0, wx.ALIGN_TOP)
        self.HeaderSizer.Add((0, 0), 3)   # Add a stretchable space
        self.HeaderSizer.Add(self.LogLevelText, 0, wx.ALIGN_TOP)
        self.HeaderSizer.Add(self.LogLevelChoice, 0, wx.ALIGN_TOP)
        self.HeaderSizer.Add((0, 0), 1)   # Add a smaller stretchable space

        self.logText = wx.TextCtrl(self, -1, style=style)

        self.LogSizer = wx.BoxSizer(wx.VERTICAL)
        self.LogSizer.Add(self.HeaderSizer, 0, wx.EXPAND)
        self.LogSizer.Add(self.logText, 1, wx.EXPAND)
        self.SetSizer(self.LogSizer)

        self.Bind(wx.EVT_CHECKBOX, self.OnEnableBox, self.EnableBox)
        self.Bind(wx.EVT_CHOICE, self.OnLogLevel, self.LogLevelChoice)

    def EnableLogger(self):
        if ireEmbedded:
            # Callback to a Python function (via interpreter)
            callback = wx.PostEvent
            # Try to be clever and pass the (wrapped) C function as the
            # callback.  If a C function is passed, the ireLogger module
            # can call it directly.  If we can't find the C function,
            # we'll use the Python callback function (wx.PostEvent).
            try:
                callback = wx._core.PostEvent
            except AttributeError as e:
                print('EnableLogger warning: could not find C function:')
                print(e)
            ireLogger.SetTextOutput(callback, UpdateLogEvent, self)
            self.EnableBox.SetValue(True)

    def DisableLogger(self):
        if ireEmbedded:
            ireLogger.ClearTextOutput()
            self.EnableBox.SetValue(False)

    # Event handlers

    def OnEnableBox(self, event):
        if event.IsChecked():
            self.EnableLogger()
        else:
            self.DisableLogger()

    def OnLogLevel(self, event):
        if ireEmbedded:
            idx = event.GetSelection()
            if 0 <= idx < len(self._LOG_LEVELS):
                _, level_enum = self._LOG_LEVELS[idx]
                ireLogger.SetLevel(int(level_enum))

    def OnUpdateLog(self, evt):
        self.logText.AppendText(evt.msg)
