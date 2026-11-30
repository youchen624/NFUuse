using System;
using System.Collections.Generic;
using System.Linq;
using System.Web;
using System.Web.Mvc;


using prj41343131HW4.Models;

namespace prj41343131HW4.Controllers
{
    public class LoginController : Controller
    {
        Database1Entities db = new Database1Entities();
        // GET: Login
        public ActionResult Index()
        {
            return View();
        }

        //public ActionResult Login() { return View(); }

        [HttpPost]
        public ActionResult Login(string username, string password) {
            users user = db.users.FirstOrDefault(u => u.username == username);
            if (user != null && user.password == password) {
                Session["user_id"] = user.id;
                Session["username"] = username;
                TempData["Message"] = "成功登入！";
                return RedirectToAction("Index", "Profile");
            }
            TempData["Message"] = "帳密錯誤";
            return RedirectToAction("Index", "Login");
        }
    }
}