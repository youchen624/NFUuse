using System;
using System.Collections.Generic;
using System.Linq;
using System.Web;
using System.Web.Mvc;

using prj41343131HW4.Models;

namespace prj41343131HW4.Controllers
{
    public class RegisterController : Controller
    {
        Database1Entities db = new Database1Entities();
        // GET: Register
        public ActionResult Index()
        {
            return View();
        }

        public ActionResult Register() { return View(); }

        [HttpPost]
        public ActionResult Register(string username, string password) {
            try
            {
                users user = new users();
                user.username = username;
                user.password = password;
                //user.created_at = null;
                db.users.Add(user);
                db.SaveChanges();
                TempData["Message"] = "註冊成功！請使用新帳號登入";
                return RedirectToAction("Index", "Login");
            }
            catch (System.Data.Entity.Infrastructure.DbUpdateException) {
                TempData["Message"] = "註冊失敗，帳號重複或資料格式錯誤";
                return RedirectToAction("Index", "Register");
            }
            catch (Exception ex)
            {
                TempData["Message"] = "系統發生預期外錯誤：" + ex.Message;
                return RedirectToAction("Index");
            }
        }
    }
}