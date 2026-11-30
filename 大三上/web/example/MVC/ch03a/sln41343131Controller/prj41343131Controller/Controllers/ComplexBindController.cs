using prj41343131Controller.Models;
using System;
using System.Collections.Generic;
using System.Linq;
using System.Web;
using System.Web.Mvc;

namespace prj41343131Controller.Controllers
{
    public class ComplexBindController : Controller
    {
        // GET: ComplexBind
        public ActionResult Index()
        {
            return View();
        }
        // GET: ComplexBind
        public ActionResult Create()
        {
            return View();
        }

        [HttpPost]
        public ActionResult Create(Product product)
        {
            ViewBag.Id = product.Id;
            ViewBag.Name = product.Name;
            ViewBag.Price = product.Price;
            return View();
        }
    }
}