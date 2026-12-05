# SPDX-License-Identifier: MIT OR LicenseRef-CISST
#
# Author(s): Chris Abidin, Andrew LaMora
# Created on: 2004-04-30
#
# Copyright (c) 2004-2007 Johns Hopkins University

#ireInputBox.py
"""
The IRE Simple Input Box

Creates a wx dialog box that prompts the user for input:

Input: Two dictionary objects, of labels and data, keyed identically.
    ireInputBox(None, -1, Demo Input, dictLabels, dictData
    ... with Demo Input in quotes of course

Note: Currently, this dialog box displays the dialog size and position and
      updates them as you move or resize the dialog box.
"""

#import wxPython GUI package
import wx

#create a class derived from wxFrame
class ireInputBox( wx.Frame ):

	def __init__ (self, parent, id, title):
	    #call the base class init method to create the frame
		wx.Frame.__init__(self, parent, id, title)
		
		# Associate some events with methods of this class
		self.Bind(wx.EVT_SIZE, self.OnSize)
		self.Bind(wx.EVT_MOVE, self.OnMove)
		#Add the panel and some controls
		panel = wx.Panel(self, -1)
		label1 = wx.StaticText(panel, -1, "Size:")
		label2 = wx.StaticText(panel, -1, "Pos:")
		self.sizeCtrl = wx.TextCtrl(panel, -1, "", style = wx.TE_READONLY)
		self.posCtrl = wx.TextCtrl(panel, -1, "", style = wx.TE_READONLY)
		self.panel = panel
		
		# Use some sizers for layout of the widgets
		sizer = wx.FlexGridSizer(2, 2, 5, 5)
		sizer.Add(label1)
		sizer.Add(self.sizeCtrl)
		sizer.Add(label2)
		sizer.Add(self.posCtrl)
		
		border = wx.BoxSizer()
		border.Add(sizer, 0, wx.ALL, 15)
		panel.SetSizerAndFit(border)
		self.Fit()
        
    
	# This method is called by the System when the window is resized,
	# because of the association above.
	def OnSize(self, event):
		size = event.GetSize()
		self.sizeCtrl.SetValue("%s, %s" % (size.width, size.height))
		# tell the event system to continue looking for an event handler,
		# so the default handler will get called.
		event.Skip()

	# This method is called by the System when the window is moved,
	# because of the association above.
	def OnMove(self, event):
		pos = event.GetPosition()
		self.posCtrl.SetValue("%s, %s" % (pos.x, pos.y))



