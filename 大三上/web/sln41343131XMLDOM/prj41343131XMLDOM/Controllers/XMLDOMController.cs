using System;
using System.Collections.Generic;
using System.Linq;
using System.Web;
using System.Web.Mvc;
using System.Xml;

namespace prj41343131XMLDOM.Controllers
{
    public class XMLDOMController : Controller
    {
        // GET: XMLDOM
        public ActionResult Index()
        {
            return View();
        }
        public string Example1()
        {
            string show = "";
            XmlDocument xmlDoc = new XmlDocument();
            xmlDoc.Load("http://140.130.35.72/dom/javascript/book1.xml");
            //xmlDoc.Load("book1.xml");
            //book1.xml 需存放在C:\Program Files (x86)\IIS Express 目錄下

            show += "<hr /><h2>資料顯示</h2><hr />";
            show += xmlDoc.GetElementsByTagName("title")[0].InnerText + "<br />";
            show += xmlDoc.GetElementsByTagName("author")[0].InnerText + "<br />";
            show += xmlDoc.GetElementsByTagName("year")[0].InnerText + "<br />";
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        public string Example2()
        {
            string show = "";
            XmlDocument xmlDoc = new XmlDocument();
            xmlDoc.Load("http://140.130.35.72/dom/javascript/book2.xml");
            show += "<hr /><h2>資料顯示</h2><hr />";
            XmlNodeList titleNodeList = xmlDoc.GetElementsByTagName("title");
            for (int i = 0; i < titleNodeList.Count; i++)
                show += titleNodeList[i].InnerText + "<br />";
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        public string Example3()
        {
            string show = "";
            XmlDocument xmlDoc = new XmlDocument();
            xmlDoc.Load("http://140.130.35.72/dom/javascript/book3.xml");
            show += "<hr /><h2>資料顯示</h2><hr />";
            show += xmlDoc.GetElementsByTagName("title")[0].InnerText + "<br />";
            show += xmlDoc.GetElementsByTagName("author")[0].InnerText + "<br />";
            show += xmlDoc.GetElementsByTagName("year")[0].InnerText + "<br />";
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        public string Example4()
        {
            string show = "";
            XmlDocument xmlDoc = new XmlDocument();
            xmlDoc.Load("http://140.130.35.72/dom/javascript/book2.xml");
            XmlNodeList fnodeList = xmlDoc.DocumentElement.ChildNodes;
            //取出根標籤(Documentlement)(bookstore)下的第一層子標籤(book)
            show += "<hr /><h2>資料顯示</h2><hr />";
            for (int i = 0; i < fnodeList.Count; i++)
            {
                if (fnodeList[i].NodeType.ToString() == "Element")  //Process only element nodes (type 1 是Element)         
                    show += fnodeList[i].Name + "<br />";
            }
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        // HW DOMHW1
        // GET: /XMLDOM/DOMHW1
        public string DOMHW1()
        {
            string show = "<hr /><h2>資料顯示</h2><hr />";

            XmlDocument xmlDoc = new XmlDocument();
            xmlDoc.Load("http://140.130.35.72/dom/javascript/book2.xml");

            XmlNode root = xmlDoc.DocumentElement;
            if (root != null)
            {
                for (int i = 0; i < root.ChildNodes.Count; i++)
                {
                    XmlNode book = root.ChildNodes[i];
                    if (book.NodeType.ToString() == "Element")
                    {
                        show += book.Name + "<br />";
                        for (int j = 0; j < book.ChildNodes.Count; j++)
                        {
                            XmlNode child = book.ChildNodes[j];
                            if (child.NodeType.ToString() == "Element")
                            {
                                show += child.Name + " : " + child.InnerText + "<br />";
                            }
                        }
                    }
                }
            }

            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        // HW DOMHW2
        // GET: /XMLDOM/DOMHW2
        public string DOMHW2()
        {
            string show = "<h2>書名表格顯示</h2><hr />";
            show += "<table border='1'>";
            show += "<tr><th>書號</th><th>書名</th><th>作者</th><th>價錢</th></tr>";

            XmlDocument xmlDoc = new XmlDocument();
            xmlDoc.Load("http://140.130.35.72/dom/javascript/book5.xml");

            XmlNode root = xmlDoc.DocumentElement;
            if (root != null)
            {
                for (int i = 0; i < root.ChildNodes.Count; i++)
                {
                    XmlNode book = root.ChildNodes[i];
                    if (book.NodeType.ToString() == "Element")
                    {
                        string code = "";
                        string title = "";
                        string authors = "";
                        string price = "";

                        for (int j = 0; j < book.ChildNodes.Count; j++)
                        {
                            XmlNode child = book.ChildNodes[j];
                            if (child.NodeType.ToString() == "Element")
                            {
                                switch (child.Name)
                                {
                                    case "code":
                                        code = child.InnerText;
                                        break;
                                    case "title":
                                        title = child.InnerText;
                                        break;
                                    case "authorlist":
                                        for (int k = 0; k < child.ChildNodes.Count; k++)
                                        {
                                            XmlNode authorNode = child.ChildNodes[k];
                                            if (authorNode.NodeType.ToString() == "Element")
                                            {
                                                if (authors != "")
                                                {
                                                    authors += " ";
                                                }
                                                authors += authorNode.InnerText;
                                            }
                                        }
                                        break;
                                    case "price":
                                        price = child.InnerText;
                                        break;
                                }
                            }
                        }

                        show += "<tr>";
                        show += "<td>" + code + "</td>";
                        show += "<td>" + title + "</td>";
                        show += "<td>" + authors + "</td>";
                        show += "<td>" + price + "</td>";
                        show += "</tr>";
                    }
                }
            }

            show += "</table>";
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        // HW DOMHW3
        // GET: /XMLDOM/DOMHW3
        public string DOMHW3()
        {
            string show = "<h2>書名表格顯示</h2><hr />";
            show += "<table border='1'>";
            show += "<tr><th>書號</th><th>書名</th><th>作者</th><th>價錢</th><th>是否有存貨</th></tr>";

            XmlDocument xmlDoc = new XmlDocument();
            xmlDoc.Load("http://140.130.35.72/dom/javascript/book5.xml");

            XmlNode root = xmlDoc.DocumentElement;
            if (root != null)
            {
                for (int i = 0; i < root.ChildNodes.Count; i++)
                {
                    XmlNode book = root.ChildNodes[i];
                    if (book.NodeType.ToString() == "Element")
                    {
                        string code = "";
                        string title = "";
                        string authors = "";
                        string price = "";
                        string sales = (book.Attributes != null && book.Attributes["sales"] != null)
                            ? book.Attributes["sales"].Value
                            : "";

                        for (int j = 0; j < book.ChildNodes.Count; j++)
                        {
                            XmlNode child = book.ChildNodes[j];
                            if (child.NodeType.ToString() == "Element")
                            {
                                switch (child.Name)
                                {
                                    case "code":
                                        code = child.InnerText;
                                        break;
                                    case "title":
                                        title = child.InnerText;
                                        break;
                                    case "authorlist":
                                        for (int k = 0; k < child.ChildNodes.Count; k++)
                                        {
                                            XmlNode authorNode = child.ChildNodes[k];
                                            if (authorNode.NodeType.ToString() == "Element")
                                            {
                                                if (authors != "")
                                                {
                                                    authors += " ";
                                                }
                                                authors += authorNode.InnerText;
                                            }
                                        }
                                        break;
                                    case "price":
                                        price = child.InnerText;
                                        break;
                                }
                            }
                        }

                        show += "<tr>";
                        show += "<td>" + code + "</td>";
                        show += "<td>" + title + "</td>";
                        show += "<td>" + authors + "</td>";
                        show += "<td>" + price + "</td>";
                        show += "<td>" + sales + "</td>";
                        show += "</tr>";
                    }
                }
            }

            show += "</table>";
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        // HW DOMHW4
        // GET: /XMLDOM/DOMHW4
        public string DOMHW4()
        {
            string show = "<h2>書名表格顯示</h2><hr />";
            show += "<table border='1'>";
            show += "<tr><th>書號</th><th>書名</th><th>作者</th><th>價錢</th><th>是否有存貨</th></tr>";

            XmlDocument xmlDoc = new XmlDocument();
            xmlDoc.Load("http://140.130.35.72/dom/javascript/book5.xml");

            XmlNode root = xmlDoc.DocumentElement;
            if (root != null)
            {
                for (int i = 0; i < root.ChildNodes.Count; i++)
                {
                    XmlNode book = root.ChildNodes[i];
                    if (book.NodeType.ToString() == "Element")
                    {
                        string code = "";
                        string title = "";
                        string authors = "";
                        string price = "";
                        string sales = (book.Attributes != null && book.Attributes["sales"] != null)
                            ? book.Attributes["sales"].Value
                            : "";

                        for (int j = 0; j < book.ChildNodes.Count; j++)
                        {
                            XmlNode child = book.ChildNodes[j];
                            if (child.NodeType.ToString() == "Element")
                            {
                                switch (child.Name)
                                {
                                    case "code":
                                        code = child.InnerText;
                                        break;
                                    case "title":
                                        title = child.InnerText;
                                        break;
                                    case "authorlist":
                                        for (int k = 0; k < child.ChildNodes.Count; k++)
                                        {
                                            XmlNode authorNode = child.ChildNodes[k];
                                            if (authorNode.NodeType.ToString() == "Element")
                                            {
                                                authors += authorNode.InnerText + "<br />";
                                            }
                                        }
                                        break;
                                    case "price":
                                        price = child.InnerText;
                                        break;
                                }
                            }
                        }

                        show += "<tr>";
                        show += "<td>" + code + "</td>";
                        show += "<td>" + title + "</td>";
                        show += "<td>" + authors + "</td>";
                        show += "<td>" + price + "</td>";
                        show += "<td>" + sales + "</td>";
                        show += "</tr>";
                    }
                }
            }

            show += "</table>";
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        public string Example5()
        {
            string show = "";
            XmlDocument xmlDoc = new XmlDocument();
            xmlDoc.Load("http://140.130.35.72/dom/javascript/book3.xml");
            XmlNodeList xnodeList = xmlDoc.GetElementsByTagName("book")[0].ChildNodes;
            //取出第一個book標籤內下的所有子標籤
            XmlNode currentNode = xmlDoc.GetElementsByTagName("book")[0].FirstChild;
            //取出第一個book標籤內下的第一個子標籤(title)
            show += "<h2>資料顯示</h2><hr />";
            for (int i = 0; i < xnodeList.Count; i++)
            {
                if (currentNode.NodeType.ToString() == "Element")
                {
                    show += currentNode.Name + " : ";
                    show += currentNode.InnerText + "<br />";
                    currentNode = currentNode.NextSibling;
                }
            }
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        public string Example6()
        {
            string show = "";
            XmlDocument xmlDoc = new XmlDocument();
            xmlDoc.Load("http://140.130.35.72/dom/javascript/book1.xml");
            show += xmlDoc.GetElementsByTagName("title")[0].InnerText + " <br/>";
            show += xmlDoc.GetElementsByTagName("title")[0].Attributes["lang"].Value;
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        public string Example7()
        {
            string show = "";
            string text = "";
            XmlDocument xmlDoc = new XmlDocument();
            text = "<bookstore><book>";
            text = text + "<title>Everyday Italian</title>";
            text = text + "<author>Giada De Laurentiis</author>";
            text = text + "<year>2005</year>";
            text = text + "</book></bookstore>";
            xmlDoc.LoadXml(text);
            show += "<h2>資料顯示</h2><hr />";
            show += xmlDoc.GetElementsByTagName("title")[0].InnerText + " <br/>";
            show += xmlDoc.GetElementsByTagName("author")[0].InnerText + " <br/>";
            show += xmlDoc.GetElementsByTagName("year")[0].InnerText + " <br/>";
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        public string Example8()
        {
            string show = "";
            XmlDocument xmlDoc = new XmlDocument();
            xmlDoc.Load("http://140.130.35.72/dom/javascript/book3.xml");
            XmlNodeList nodeList = xmlDoc.GetElementsByTagName("book")[0].ChildNodes;
            //取出第一個book標籤內下的所有子標籤
            show += "<h2>資料顯示</h2><hr />";
            show += "<table border='1'><tr><td>節點</td><td>內容</td></tr>";
            for (int i = 0; i < nodeList.Count; i++)
            {
                show += "<tr><td>" + nodeList[i].Name + "</td>";
                show += "<td>" + nodeList[i].InnerText + "</td></tr>";
            }
            show += "</table>";
            show += xmlDoc.GetElementsByTagName("title")[0].InnerText + " <br/>";
            show += xmlDoc.GetElementsByTagName("title")[0].Attributes["lang"].Value;
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        public string Example9()
        {
            string show = "";
            XmlDocument xmlDoc = new XmlDocument();
            xmlDoc.Load("http://140.130.35.72/dom/javascript/book4.xml");
            show += "<h2>顯示XML文件的節點元素和屬性</h2><hr />";
            show += xmlDoc.DocumentElement.Name + " (" + xmlDoc.DocumentElement.InnerText + ")<br />";
            //顯示根元素名稱(booklist)
            XmlNodeList fnodeList = xmlDoc.DocumentElement.ChildNodes;
            //取出根標籤(Documentlement)(booklist)下的第一層子標籤(book)
            for (int i = 0; i < fnodeList.Count; i++)
            {
                show += "&nbsp;&nbsp;+-- " + i + ":" + fnodeList[i].Name;
                show += "(" + fnodeList[i].InnerText + ") <br />";
                if (fnodeList[i].HasChildNodes)
                {
                    XmlNodeList snodeList = fnodeList[i].ChildNodes;
                    //取出第一層子標籤下的子標籤(相對根表籤是第二層)(code, title, authorlist, price)
                    for (int j = 0; j < snodeList.Count; j++)
                    {
                        show += "&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;+-- " + snodeList[j].Name;
                        show += "(" + snodeList[j].InnerText + ")<br />";
                    }
                }
            }
            show += "<hr />";
            XmlNodeList books = xmlDoc.GetElementsByTagName("book");
            for (int i = 0; i < books.Count; i++)
            {
                show += books[i].Name + "(" + i + "):";
                show += books[i].Attributes["sales"].Value + "&nbsp;&nbsp;";
            }
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        // HW DOMHW5
        // GET: /XMLDOM/DOMHW5
        public string DOMHW5()
        {
            string show = "<h2>顯示XML文件的節點元素和屬性</h2><hr />";

            XmlDocument xmlDoc = new XmlDocument();
            xmlDoc.Load("http://140.130.35.72/dom/javascript/book5.xml");

            XmlNode root = xmlDoc.DocumentElement;
            if (root != null)
            {
                show += root.Name + " (" + root.InnerText + ")<br />";

                XmlNodeList fnodeList = root.ChildNodes;
                for (int i = 0; i < fnodeList.Count; i++)
                {
                    if (fnodeList[i].NodeType.ToString() == "Element")
                    {
                        show += "&nbsp;&nbsp;+-- " + i + ":" + fnodeList[i].Name;
                        show += "(" + fnodeList[i].InnerText + ") <br />";

                        if (fnodeList[i].HasChildNodes)
                        {
                            XmlNodeList snodeList = fnodeList[i].ChildNodes;
                            for (int j = 0; j < snodeList.Count; j++)
                            {
                                if (snodeList[j].NodeType.ToString() == "Element")
                                {
                                    show += "&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;+-- " + snodeList[j].Name;
                                    show += "(" + snodeList[j].InnerText + ")<br />";

                                    if (snodeList[j].HasChildNodes)
                                    {
                                        XmlNodeList tnodeList = snodeList[j].ChildNodes;
                                        for (int k = 0; k < tnodeList.Count; k++)
                                        {
                                            show += "&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;+-- " + tnodeList[k].Name;
                                            show += "(" + tnodeList[k].InnerText + ")<br />";
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }

            show += "<hr />";
            XmlNodeList books = xmlDoc.GetElementsByTagName("book");
            for (int i = 0; i < books.Count; i++)
            {
                string sales = (books[i].Attributes != null && books[i].Attributes["sales"] != null)
                    ? books[i].Attributes["sales"].Value
                    : "";
                show += books[i].Name + "(" + i + "):" + sales + "&nbsp;&nbsp;";
            }

            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        // HW DOMHW6
        // GET: /XMLDOM/DOMHW6
        public string DOMHW6()
        {
            string show = "<h2>台灣各區域PM2.5值</h2><hr />";
            show += "<table border='1'>";
            show += "<tr><th>測站名稱</th><th>縣市名稱</th><th>空氣品質</th><th>資料建置日期</th><th>PM2.5</th></tr>";

            XmlDocument xmlDoc = new XmlDocument();
            // 環境部即時 API：https://data.moenv.gov.tw/api/v2/aqx_p_432?api_key=af57253c-e838-46da-a1f5-12b43afd75f3&limit=1000&sort=ImportDate%20desc&format=XML
            xmlDoc.Load("http://140.130.35.72/dom/javascript/aqx_p_432.xml");

            XmlNodeList dataList = xmlDoc.GetElementsByTagName("data");
            for (int i = 0; i < dataList.Count; i++)
            {
                XmlNode dataNode = dataList[i];
                if (dataNode.NodeType.ToString() == "Element")
                {
                    string sitename = "";
                    string county = "";
                    string status = "";
                    string publishtime = "";
                    string pm25 = "";

                    for (int j = 0; j < dataNode.ChildNodes.Count; j++)
                    {
                        XmlNode child = dataNode.ChildNodes[j];
                        if (child.NodeType.ToString() == "Element")
                        {
                            switch (child.Name.ToLower())
                            {
                                case "sitename":
                                    sitename = child.InnerText;
                                    break;
                                case "county":
                                    county = child.InnerText;
                                    break;
                                case "status":
                                    status = child.InnerText;
                                    break;
                                case "publishtime":
                                    publishtime = child.InnerText;
                                    break;
                                case "pm2.5":
                                    pm25 = child.InnerText;
                                    break;
                            }
                        }
                    }

                    show += "<tr>";
                    show += "<td>" + sitename + "</td>";
                    show += "<td>" + county + "</td>";
                    show += "<td>" + status + "</td>";
                    show += "<td>" + publishtime + "</td>";
                    show += "<td>" + pm25 + "</td>";
                    show += "</tr>";
                }
            }

            show += "</table>";
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        // HW DOMHW7
        // GET: /XMLDOM/DOMHW7
        public string DOMHW7()
        {
            string show = "<h2>台灣各區域PM2.5值</h2><hr />";
            show += "<table border='1'>";
            show += "<tr><th>測站名稱</th><th>縣市名稱</th><th>空氣狀態</th><th>資料建置日期</th><th>PM2.5</th></tr>";

            XmlDocument xmlDoc = new XmlDocument();
            // 環境部即時 API：https://data.moenv.gov.tw/api/v2/aqx_p_432?api_key=af57253c-e838-46da-a1f5-12b43afd75f3&limit=1000&sort=ImportDate%20desc&format=XML
            xmlDoc.Load("http://140.130.35.72/dom/javascript/aqx_p_432.xml");

            XmlNodeList dataList = xmlDoc.GetElementsByTagName("data");
            for (int i = 0; i < dataList.Count; i++)
            {
                XmlNode dataNode = dataList[i];
                if (dataNode.NodeType.ToString() == "Element")
                {
                    string sitename = "";
                    string county = "";
                    string status = "";
                    string publishtime = "";
                    string pm25 = "";

                    for (int j = 0; j < dataNode.ChildNodes.Count; j++)
                    {
                        XmlNode child = dataNode.ChildNodes[j];
                        if (child.NodeType.ToString() == "Element")
                        {
                            switch (child.Name.ToLower())
                            {
                                case "sitename":
                                    sitename = child.InnerText;
                                    break;
                                case "county":
                                    county = child.InnerText;
                                    break;
                                case "status":
                                    status = child.InnerText;
                                    break;
                                case "publishtime":
                                    publishtime = child.InnerText;
                                    break;
                                case "pm2.5":
                                    pm25 = child.InnerText;
                                    break;
                            }
                        }
                    }

                    string pm25Display = pm25;
                    double pm25Value;
                    if (double.TryParse(pm25, out pm25Value))
                    {
                        string color;
                        if (pm25Value <= 15)
                        {
                            color = "green";
                        }
                        else if (pm25Value <= 35)
                        {
                            color = "blue";
                        }
                        else if (pm25Value <= 65)
                        {
                            color = "orange";
                        }
                        else
                        {
                            color = "red";
                        }
                        pm25Display = "<span style='color:" + color + ";'>" + pm25 + "</span>";
                    }

                    show += "<tr>";
                    show += "<td>" + sitename + "</td>";
                    show += "<td>" + county + "</td>";
                    show += "<td>" + status + "</td>";
                    show += "<td>" + publishtime + "</td>";
                    show += "<td>" + pm25Display + "</td>";
                    show += "</tr>";
                }
            }

            show += "</table>";
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

        // HW DOMHW8
        // GET: /XMLDOM/DOMHW8
        public string DOMHW8()
        {
            string show = "<h2>資料顯示</h2><hr />";

            System.Net.ServicePointManager.SecurityProtocol = System.Net.SecurityProtocolType.Tls12;
            XmlDocument xmlDoc = new XmlDocument();
            // 標準 RSS 2.0：中央社即時新聞（國際焦點）
            xmlDoc.Load("https://feeds.feedburner.com/rsscna/intworld");
            // 亦相容 Atom 格式（例如公視新聞網）：
            // xmlDoc.Load("https://news.pts.org.tw/xml/newsfeed.xml");

            XmlNodeList channelList = xmlDoc.GetElementsByTagName("channel");
            XmlNodeList feedList = xmlDoc.GetElementsByTagName("feed");
            bool isRss = channelList.Count > 0;
            bool isAtom = !isRss && feedList.Count > 0;

            // 1. 顯示頻道基本資訊（支援 RSS 2.0 <channel> 與 Atom <feed>）
            if (isRss)
            {
                XmlNode channel = channelList[0];
                for (int i = 0; i < channel.ChildNodes.Count; i++)
                {
                    XmlNode child = channel.ChildNodes[i];
                    if (child.NodeType.ToString() == "Element")
                    {
                        switch (child.LocalName)
                        {
                            case "title":
                            case "link":
                            case "description":
                            case "language":
                            case "copyright":
                                show += child.Name + " : " + child.InnerText + "<br />";
                                break;
                            case "image":
                                string imgUrl = "";
                                for (int k = 0; k < child.ChildNodes.Count; k++)
                                {
                                    if (child.ChildNodes[k].NodeType.ToString() == "Element" && child.ChildNodes[k].LocalName == "url")
                                    {
                                        imgUrl = child.ChildNodes[k].InnerText;
                                        break;
                                    }
                                }
                                if (!string.IsNullOrEmpty(imgUrl))
                                {
                                    show += child.Name + " : <img src=\"" + imgUrl + "\" alt=\"channel image\" /><br />";
                                }
                                else
                                {
                                    show += child.Name + " : " + child.InnerText + "<br />";
                                }
                                break;
                        }
                    }
                }
            }
            else if (isAtom)
            {
                XmlNode feed = feedList[0];
                for (int i = 0; i < feed.ChildNodes.Count; i++)
                {
                    XmlNode child = feed.ChildNodes[i];
                    if (child.NodeType.ToString() == "Element")
                    {
                        switch (child.LocalName)
                        {
                            case "title":
                            case "subtitle":
                            case "updated":
                            case "rights":
                                show += child.LocalName + " : " + child.InnerText + "<br />";
                                break;
                            case "link":
                                string feedLink = (child.Attributes != null && child.Attributes["href"] != null)
                                    ? child.Attributes["href"].Value
                                    : child.InnerText;
                                if (!string.IsNullOrEmpty(feedLink))
                                {
                                    show += child.LocalName + " : " + feedLink + "<br />";
                                }
                                break;
                            case "logo":
                            case "icon":
                                if (!string.IsNullOrEmpty(child.InnerText))
                                {
                                    show += child.LocalName + " : <img src=\"" + child.InnerText + "\" alt=\"feed image\" /><br />";
                                }
                                break;
                        }
                    }
                }
            }

            // 2. 顯示文章列表（支援 RSS 2.0 <item> 與 Atom <entry>）
            show += "<table border='1'>";
            show += "<tr><th>標題</th><th>連結</th><th>發佈日期</th><th>內容摘要</th></tr>";

            XmlNodeList articleList = isRss
                ? xmlDoc.GetElementsByTagName("item")
                : xmlDoc.GetElementsByTagName("entry");

            for (int i = 0; i < articleList.Count; i++)
            {
                XmlNode article = articleList[i];
                if (article.NodeType.ToString() == "Element")
                {
                    string title = "";
                    string link = "";
                    string pubDate = "";
                    string description = "";

                    for (int j = 0; j < article.ChildNodes.Count; j++)
                    {
                        XmlNode child = article.ChildNodes[j];
                        if (child.NodeType.ToString() == "Element")
                        {
                            switch (child.LocalName)
                            {
                                case "title":
                                    title = child.InnerText;
                                    break;
                                case "link":
                                    if (child.Attributes != null && child.Attributes["href"] != null)
                                    {
                                        string rel = child.Attributes["rel"] != null ? child.Attributes["rel"].Value : "";
                                        if (string.IsNullOrEmpty(link) || rel == "alternate")
                                        {
                                            link = child.Attributes["href"].Value;
                                        }
                                    }
                                    else if (!string.IsNullOrEmpty(child.InnerText))
                                    {
                                        link = child.InnerText;
                                    }
                                    break;
                                case "pubDate":
                                case "published":
                                    pubDate = child.InnerText;
                                    break;
                                case "updated":
                                    if (string.IsNullOrEmpty(pubDate))
                                    {
                                        pubDate = child.InnerText;
                                    }
                                    break;
                                case "description":
                                case "summary":
                                    description = child.InnerText;
                                    break;
                                case "content":
                                    if (string.IsNullOrEmpty(description))
                                    {
                                        description = child.InnerText;
                                    }
                                    break;
                            }
                        }
                    }

                    string linkHtml = string.IsNullOrEmpty(link)
                        ? ""
                        : "<a href=\"" + link + "\" target=\"_blank\">" + link + "</a>";

                    show += "<tr>";
                    show += "<td>" + title + "</td>";
                    show += "<td>" + linkHtml + "</td>";
                    show += "<td>" + pubDate + "</td>";
                    show += "<td>" + description + "</td>";
                    show += "</tr>";
                }
            }

            show += "</table>";
            show += "<hr /> 課程:Web技術與應用";
            return show;
        }

    }

}