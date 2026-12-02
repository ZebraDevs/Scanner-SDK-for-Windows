using System;
using System.Collections.Generic;
using System.ComponentModel;
using System.Data;
using System.Drawing;
using System.Text;
using System.Windows.Forms;
using System.Xml;

namespace Scanner_SDK_Sample_Application
{
    public partial class TopologyPopupForm : Form
    {
        public TopologyPopupForm()
        {
            InitializeComponent();
        }

        private void close_Click(object sender, EventArgs e)
        {
            this.Close();
        }

        public void buildTopologyTree(string strXml)
        {
            XmlDocument xdoc = new XmlDocument();
            xdoc.XmlResolver = null;
            xdoc.LoadXml(strXml);
            treeView1.Nodes.Clear();

            XmlNode startNode = xdoc.DocumentElement.ChildNodes[0].ChildNodes[0];
            treeView1.Nodes.Add(new TreeNode("scanners", 0, 0));
            TreeNode tNode = new TreeNode();
            tNode = treeView1.Nodes[0];
            AddNode(startNode, tNode);
        }

        private void getModelAndIcon(XmlNodeList nodeList,ref string scanner_ID, ref string model_name, ref int index)
        {
            XmlNode xNode;
            for (int i = 0; i <= nodeList.Count - 1; i++)
            {
                xNode = nodeList[i];
                if ("modelnumber" == xNode.Name)
                {
                    if ((xNode.ChildNodes.Count > 0) && (null != xNode.ChildNodes[0].Value))
                    {
                        model_name = xNode.ChildNodes[0].Value;
                    }
                    else
                    {
                        model_name = "Unknown";
                    }
                    index = 1;
                }
                else if ("scannerID" == xNode.Name)
                {
                    scanner_ID = xNode.ChildNodes[0].Value;
                }
                else if ("scanner" == xNode.Name)
                {
                    index = 1;
                    return; //cradel model name follows child scanners
                    // so if it returns from here, model_name will have cradle model name  
                }
            }
            return;
        }

        private void AddNode(XmlNode inXmlNode, TreeNode inTreeNode)
        {
            XmlNode xNode;
            TreeNode tNode;
            XmlNodeList nodeList;
            int i, j;



            if (inXmlNode.HasChildNodes)
            {
                nodeList = inXmlNode.ChildNodes;
                string model_name = "";
                string scanner_ID = "";
                int index = 0;

                for (i = 0, j = 0; i <= nodeList.Count - 1; i++)
                {
                    xNode = nodeList[i];
                    if (xNode.HasChildNodes)
                    {
                        if ("scanner" == xNode.Name)
                        {
                            getModelAndIcon(xNode.ChildNodes,ref scanner_ID, ref model_name, ref index);
                            inTreeNode.Nodes.Add(new TreeNode("ID = "+scanner_ID+" : "+model_name, index, index));
                            tNode = inTreeNode.Nodes[j++];
                            AddNode(xNode, tNode);
                        }
                    }
                }
            }
        }

        private void label1_Click(object sender, EventArgs e)
        {

        }
    }
}