using System;
using System.Collections.Generic;
using System.Linq;
using System.Web;
using System.Web.Mvc;
using System.Web.Security;
using prj41343131HW11.Models;

namespace prj41343131HW11.Controllers
{
    [Authorize]
    public class MemberController : Controller
    {
        dbShoppingCarEntities db = new dbShoppingCarEntities();

        // GET: Member/Index
        public ActionResult Index()
        {
            var products = db.tProduct.OrderByDescending(m => m.fId).ToList();
            return View("../Home/Index", "_LayoutMember", products);
        }

        // GET: Member/Logout
        public ActionResult Logout()
        {
            FormsAuthentication.SignOut();
            return RedirectToAction("Login", "Home");
        }

        // GET: Member/ShoppingCar
        public ActionResult ShoppingCar()
        {
            string fUserId = User.Identity.Name;
            var orderDetails = db.tOrderDetail
                .Where(m => m.fUserId == fUserId && m.fIsApproved == "否")
                .ToList();

            // 作業額外需求 B：自動帶出目前登入會員的地址
            var member = db.tMember.FirstOrDefault(m => m.fUserId == fUserId);
            ViewBag.Address = member != null ? member.fAddress : string.Empty;

            return View(orderDetails);
        }

        // POST: Member/ShoppingCar
        [HttpPost]
        public ActionResult ShoppingCar(string fReceiver, string fEmail, string fAddress)
        {
            string fUserId = User.Identity.Name;
            string guid = Guid.NewGuid().ToString();

            tOrder order = new tOrder();
            order.fOrderGuid = guid;
            order.fUserId = fUserId;
            order.fReceiver = fReceiver;
            order.fEmail = fEmail;
            order.fAddress = fAddress;
            order.fDate = DateTime.Now;
            db.tOrder.Add(order);

            var carList = db.tOrderDetail
                .Where(m => m.fIsApproved == "否" && m.fUserId == fUserId)
                .ToList();

            foreach (var item in carList)
            {
                item.fOrderGuid = guid;
                item.fIsApproved = "是";
            }

            db.SaveChanges();
            return RedirectToAction("OrderList");
        }

        // GET: Member/AddCar
        public ActionResult AddCar(string fPId)
        {
            string fUserId = User.Identity.Name;
            var currentCar = db.tOrderDetail
                .Where(m => m.fPId == fPId && m.fIsApproved == "否" && m.fUserId == fUserId)
                .FirstOrDefault();

            if (currentCar == null)
            {
                var product = db.tProduct
                    .Where(m => m.fPId == fPId)
                    .FirstOrDefault();

                if (product != null)
                {
                    tOrderDetail orderDetail = new tOrderDetail();
                    orderDetail.fUserId = fUserId;
                    orderDetail.fPId = product.fPId;
                    orderDetail.fName = product.fName;
                    orderDetail.fPrice = product.fPrice;
                    orderDetail.fQty = 1;
                    orderDetail.fIsApproved = "否";
                    db.tOrderDetail.Add(orderDetail);
                }
            }
            else
            {
                currentCar.fQty += 1;
            }

            db.SaveChanges();
            return RedirectToAction("ShoppingCar");
        }

        // GET: Member/DeleteCar
        public ActionResult DeleteCar(int fId)
        {
            var orderDetail = db.tOrderDetail
                .Where(m => m.fId == fId)
                .FirstOrDefault();

            if (orderDetail != null)
            {
                db.tOrderDetail.Remove(orderDetail);
                db.SaveChanges();
            }

            return RedirectToAction("ShoppingCar");
        }

        // GET: Member/OrderList
        public ActionResult OrderList()
        {
            string fUserId = User.Identity.Name;
            var orders = db.tOrder
                .Where(m => m.fUserId == fUserId)
                .OrderByDescending(m => m.fDate)
                .ToList();

            return View(orders);
        }

        // GET: Member/OrderDetail
        public ActionResult OrderDetail(string fOrderGuid)
        {
            var orderDetails = db.tOrderDetail
                .Where(m => m.fOrderGuid == fOrderGuid)
                .ToList();

            return View(orderDetails);
        }

        protected override void Dispose(bool disposing)
        {
            if (disposing)
            {
                db.Dispose();
            }
            base.Dispose(disposing);
        }
    }
}
